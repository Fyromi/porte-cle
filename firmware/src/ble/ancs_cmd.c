#include "ancs_cmd.h"
#include "ancs_queue.h"

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(ancs_cmd, CONFIG_APP_LOG_LEVEL);

/* Sans réponse de l'iPhone après ce délai, la commande est considérée perdue */
#define COMMAND_TIMEOUT K_SECONDS(2) // l'iPhone répond bien plus vite d'habitude

enum command {
	CMD_NONE,
	CMD_READ,
	CMD_DISMISS,
};

static struct bt_ancs_client *ancs_c;

/* Partagé entre le thread Bluetooth et la workqueue : protégé par lock */
static struct k_spinlock lock;
static bool enabled;
static atomic_t running; /* enum command */
static uint32_t to_dismiss;
static bool dismiss_pending;

static struct k_work cmd_work;
static struct k_work_delayable timeout_work;

void ancs_cmd_done(void)
{
	atomic_set(&running, CMD_NONE);
	k_work_cancel_delayable(&timeout_work);
	k_work_submit(&cmd_work);
}

/* Prochaine commande à envoyer (l'effacement d'abord), ou CMD_NONE */
static enum command take_next(struct bt_ancs_evt_notif *notif, uint32_t *uid)
{
	k_spinlock_key_t key = k_spin_lock(&lock);
	enum command cmd = CMD_NONE;

	if (enabled && atomic_get(&running) == CMD_NONE) {
		if (dismiss_pending) {
			cmd = CMD_DISMISS;
			*uid = to_dismiss;
			dismiss_pending = false;
		} else if (ancs_queue_pop(notif)) {
			cmd = CMD_READ;
		}
		atomic_set(&running, cmd);
	}

	k_spin_unlock(&lock, key);
	return cmd;
}

static void write_response(struct bt_ancs_client *client, uint8_t err)
{
	bool dismissing = atomic_get(&running) == CMD_DISMISS;

	if (err) {
		LOG_WRN("Commande refusée par l'iPhone (err 0x%02x)", err);
	}

	/* Une lecture réussie se termine à l'arrivée du texte, pas ici */
	if (err || dismissing) {
		ancs_cmd_done();
	}
}

static int send_command(enum command cmd, const struct bt_ancs_evt_notif *notif, uint32_t uid)
{
	if (cmd == CMD_READ) {
		return bt_ancs_request_attrs(ancs_c, notif, write_response);
	}

	return bt_ancs_notification_action(ancs_c, uid, BT_ANCS_ACTION_ID_NEGATIVE,
					   write_response);
}

static void cmd_work_handler(struct k_work *work)
{
	struct bt_ancs_evt_notif notif;
	uint32_t uid = 0;
	enum command cmd = take_next(&notif, &uid);
	int err;

	if (cmd == CMD_NONE) {
		return;
	}

	err = send_command(cmd, &notif, uid);
	if (err) {
		LOG_WRN("Envoi de la commande %d impossible (err %d)", cmd, err);
		ancs_cmd_done();
		return;
	}

	k_work_reschedule(&timeout_work, COMMAND_TIMEOUT);
}

static void timeout_handler(struct k_work *work)
{
	LOG_WRN("Pas de réponse de l'iPhone");
	ancs_cmd_done();
}

void ancs_cmd_init(struct bt_ancs_client *client)
{
	ancs_c = client;
	k_work_init(&cmd_work, cmd_work_handler);
	k_work_init_delayable(&timeout_work, timeout_handler);
}

void ancs_cmd_enable(bool enable)
{
	K_SPINLOCK(&lock) {
		enabled = enable;
		atomic_set(&running, CMD_NONE);
		ancs_queue_clear();
		dismiss_pending = false;
	}

	k_work_cancel_delayable(&timeout_work);
}

void ancs_cmd_read(const struct bt_ancs_evt_notif *notif)
{
	K_SPINLOCK(&lock) {
		/*
		 * Notification remplacée (même id Bark) alors que son effacement
		 * attendait : l'effacer maintenant supprimerait le nouveau texte
		 * sans l'avoir lu. On la relit d'abord ; cette lecture l'effacera.
		 */
		if (dismiss_pending && to_dismiss == notif->notif_uid) {
			dismiss_pending = false;
		}
		ancs_queue_push(notif);
	}

	k_work_submit(&cmd_work);
}

void ancs_cmd_dismiss(uint32_t uid)
{
	K_SPINLOCK(&lock) {
		/* Remplacée pendant sa lecture : la prochaine lecture l'effacera */
		if (!ancs_queue_contains(uid)) {
			to_dismiss = uid;
			dismiss_pending = true;
		}
	}

	k_work_submit(&cmd_work);
}
