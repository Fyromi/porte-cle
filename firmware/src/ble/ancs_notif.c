#include "ancs_notif.h"
#include "ancs_cmd.h"
#include "transit/transit.h"

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(ancs_notif, CONFIG_APP_LOG_LEVEL);

static const struct phone_link_cb *app_cb;
static struct bt_ancs_client ancs_c;
static uint8_t attr_message[CONFIG_APP_PAYLOAD_MAX_LEN];

static void set_ready(bool ready)
{
	if (app_cb && app_cb->ready) {
		app_cb->ready(ready);
	}
}

/* L'iPhone signale une notification : on demande son texte */
static void notification_source_handler(struct bt_ancs_client *client, int err,
					const struct bt_ancs_evt_notif *notif)
{
	if (err || notif->evt_id == BT_ANCS_EVENT_ID_NOTIFICATION_REMOVED) {
		return;
	}

	LOG_DBG("Notification iPhone %u (événement %d, déjà présente : %d)",
		notif->notif_uid, notif->evt_id, notif->evt_flags.pre_existing);
	ancs_cmd_read(notif);
}

static void handle_message(const char *text, uint32_t uid)
{
	if (!transit_is_payload(text)) {
		LOG_DBG("Notification ignorée : %.20s", text);
		return;
	}

	LOG_INF("Horaires reçus");
	if (app_cb && app_cb->message) {
		app_cb->message(text);
	}

	/* Lue : on l'efface de l'iPhone, pour ne pas remplir son centre de notifications */
	ancs_cmd_dismiss(uid);
}

/* Texte de la notification demandée */
static void data_source_handler(struct bt_ancs_client *client,
				const struct bt_ancs_attr_response *response)
{
	if (response->command_id != BT_ANCS_COMMAND_ID_GET_NOTIF_ATTRIBUTES ||
	    response->attr.attr_id != BT_ANCS_NOTIF_ATTR_ID_MESSAGE) {
		return;
	}

	if (response->attr.attr_len > 0) {
		handle_message((const char *)response->attr.attr_data, response->notif_uid);
	}

	ancs_cmd_done();
}

int ancs_notif_init(const struct phone_link_cb *cb)
{
	int err;

	app_cb = cb;
	ancs_cmd_init(&ancs_c);

	err = bt_ancs_client_init(&ancs_c);
	if (err) {
		return err;
	}

	/* Seul le texte de la notification nous intéresse */
	return bt_ancs_register_attr(&ancs_c, BT_ANCS_NOTIF_ATTR_ID_MESSAGE,
				     attr_message, sizeof(attr_message));
}

struct bt_ancs_client *ancs_notif_client(void)
{
	return &ancs_c;
}

int ancs_notif_start(void)
{
	int err;

	err = bt_ancs_subscribe_notification_source(&ancs_c, notification_source_handler);
	if (!err) {
		err = bt_ancs_subscribe_data_source(&ancs_c, data_source_handler);
	}

	if (err) {
		LOG_ERR("Abonnement aux notifications impossible (err %d)", err);
		return err;
	}

	LOG_INF("Notifications iPhone activées");
	ancs_cmd_enable(true);
	set_ready(true);
	return 0;
}

void ancs_notif_stop(void)
{
	ancs_cmd_enable(false);
	set_ready(false);
}
