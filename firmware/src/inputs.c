#include "inputs.h"
#include "ble/phone_link.h"
#include "clock.h"
#include "events.h"
#include "boards.h"
#include "transit/transit.h"

#include <zephyr/input/input.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(inputs, CONFIG_APP_LOG_LEVEL);

// Je vais faire simple la gestion de tes bouttons est compliqué pour rien du tout, surtout que tu mets beaucoup trop d'intelligence dans les callbacks d'events.
// Chaque fois qu'une callback a lieu elle interrompt ta boucle principale et fait des actions qui ne sont pas thread safe. Il faut juste lever un flag dans la
// callback et traiter ce flag dans la boucle principale. C'est beaucoup plus simple et plus sûr.
// En plus j'ai l'impression que tu géres le changement de page de ton application alors que tu pars sur un appuie long pour oublier l'iphone ou redemarrer.


/*
 * Horaires reçus (thread Bluetooth), rangés par main sur EVT_DATA. Une liste
 * complète arrive d'un coup, une notification par panneau : on les garde tous.
 */
K_MSGQ_DEFINE(updates, sizeof(struct transit_update), TRANSIT_MAX_BOARDS + 2, 4);

static atomic_t link_ready;
static atomic_t phone_time; /* secondes depuis minuit */

/*
 * Thread Bluetooth. Renvoie true si le message vient de notre serveur (même
 * illisible ou perdu : il est effacé de l'iPhone, il ne servira plus).
 */
static bool on_message(const char *msg)
{
	struct transit_update update;

	if (!transit_is_payload(msg)) {
		return false;
	}

	LOG_INF("Horaires reçus");
	if (transit_parse(msg, &update)) {
		LOG_WRN("Message illisible");
		return true;
	}

	if (k_msgq_put(&updates, &update, K_NO_WAIT)) {
		LOG_WRN("Trop d'horaires d'un coup : message perdu");
		return true;
	}

	events_post(EVT_DATA);
	return true;
}

/* Thread Bluetooth */
static void on_link_ready(bool ready)
{
	atomic_set(&link_ready, ready);
	events_post(EVT_LINK);
}

/* Thread Bluetooth */
static void on_phone_time(int32_t sec_of_day)
{
	atomic_set(&phone_time, sec_of_day);
	events_post(EVT_TIME);
}

static const struct phone_link_cb link_cb = {
	.message = on_message,
	.ready = on_link_ready,
	.time = on_phone_time,
};

/*
 * Les deux boutons ensemble : relâchés après RESTART_HOLD_MS, le porte-clé
 * redémarre ; tenus FORGET_HOLD_MS, il oublie l'iPhone (et le relâchement qui
 * suit ne redémarre pas).
 */
#define RESTART_HOLD_MS 3000  // assez long pour ne pas redémarrer par erreur
#define FORGET_HOLD_MS  10000 // bien plus long que le redémarrage : pas de confusion

static atomic_t forget_sent;

static void forget_handler(struct k_work *work)
{
	atomic_set(&forget_sent, true);
	events_post(EVT_FORGET);
}
static K_WORK_DELAYABLE_DEFINE(forget_work, forget_handler);

/* Thread input : les deux boutons viennent d'être enfoncés ensemble */
static void both_pressed(int64_t *since)
{
	*since = k_uptime_get();
	atomic_set(&forget_sent, false);
	k_work_reschedule(&forget_work, K_MSEC(FORGET_HOLD_MS));
}

/* Thread input : l'un des deux vient d'être relâché après un appui commun */
static void both_released(int64_t since)
{
	int64_t held = k_uptime_get() - since;

	k_work_cancel_delayable(&forget_work);
	if (!atomic_get(&forget_sent) && held >= RESTART_HOLD_MS && held < FORGET_HOLD_MS) {
		events_post(EVT_RESTART);
	}
}

/* Thread input : suit l'état des deux boutons */
static void track_both_buttons(uint16_t code, bool down)
{
	static bool next_down;
	static bool prev_down;
	static bool both;
	static int64_t both_since;

	if (code == INPUT_KEY_RIGHT) {
		next_down = down;
	} else if (code == INPUT_KEY_LEFT) {
		prev_down = down;
	}

	if (next_down && prev_down && !both) {
		both = true;
		both_pressed(&both_since);
	} else if (!(next_down && prev_down) && both) {
		both = false;
		both_released(both_since);
	}
}

/* Thread input (boutons, anti-rebond fait par le driver gpio-keys) */
static void on_input(struct input_event *evt, void *user_data)
{
	if (evt->type != INPUT_EV_KEY) {
		return;
	}

	/* value == 1 : bouton enfoncé (0 : relâché) */
	track_both_buttons(evt->code, evt->value == 1);
	if (evt->value != 1) {
		return;
	}

	if (evt->code == INPUT_KEY_RIGHT) {
		events_post(EVT_NEXT);
	} else if (evt->code == INPUT_KEY_LEFT) {
		events_post(EVT_PREV);
	}
}
INPUT_CALLBACK_DEFINE(NULL, on_input, NULL);

int inputs_init(void)
{
	return phone_link_init(&link_cb);
}

bool inputs_take_data(void)
{
	struct transit_update update;
	bool applied = false;

	while (k_msgq_get(&updates, &update, K_NO_WAIT) == 0) {
		if (boards_apply(&update)) {
			clock_sync(update.clock_sec);
			applied = true;
		} else {
			LOG_INF("Horaires plus anciens que ceux déjà reçus : ignorés");
		}
	}

	if (applied) {
		boards_select_shown();
	}

	return applied;
}

void inputs_take_time(void)
{
	clock_set_exact(atomic_get(&phone_time));
}

void inputs_forget_phone(void)
{
	(void)phone_link_forget(); // pourquoi tu ignores le retour de cette fonction ? si c'est expres commentaire est le bienvenue, sinon tu devrais le traiter et loguer une erreur si besoin.
	// D'ailleurs l'erreur peut egalement etre un succes gérer par ton application pour effectuer un evenement
}

bool inputs_link_ready(void)
{
	return atomic_get(&link_ready);
}
