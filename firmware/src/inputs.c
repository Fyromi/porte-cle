#include "inputs.h"
#include "ble/ancs_link.h"
#include "clock.h"
#include "events.h"
#include "favorites.h"
#include "transit/transit.h"

#include <zephyr/input/input.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(inputs, CONFIG_APP_LOG_LEVEL);

/*
 * Dernière liste reçue (thread Bluetooth), rangée par main sur EVT_DATA.
 * Lue dans un tampon à part : un message illisible ne touche pas aux horaires.
 */
static struct transit_update received;
static struct transit_update pending;
static bool has_pending;
static K_MUTEX_DEFINE(pending_lock);

static atomic_t link_ready;
static atomic_t phone_time; /* secondes depuis minuit */

/* Thread Bluetooth */
static void on_message(const char *msg)
{
	if (transit_parse(msg, &received)) {
		LOG_WRN("Message illisible");
		return;
	}

	k_mutex_lock(&pending_lock, K_FOREVER);
	pending = received;
	has_pending = true;
	k_mutex_unlock(&pending_lock);

	events_post(EVT_DATA);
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

static const struct ancs_link_cb link_cb = {
	.message = on_message,
	.ready = on_link_ready,
	.time = on_phone_time,
};

/* Thread input (boutons, anti-rebond fait par le driver gpio-keys) */
static void on_input(struct input_event *evt, void *user_data)
{
	if (evt->type != INPUT_EV_KEY) {
		return;
	}

	/* value == 1 : bouton enfoncé (0 : relâché) */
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
	return ancs_link_init(&link_cb);
}

bool inputs_take_data(void)
{
	static struct transit_update update;
	bool taken;

	k_mutex_lock(&pending_lock, K_FOREVER);
	taken = has_pending;
	update = pending;
	has_pending = false;
	k_mutex_unlock(&pending_lock);

	if (!taken) {
		return false;
	}

	if (!favorites_apply(&update)) {
		LOG_INF("Horaires plus anciens que ceux déjà reçus : ignorés");
		return false;
	}

	clock_sync(update.clock_sec);
	return true;
}

void inputs_take_time(void)
{
	clock_set_exact(atomic_get(&phone_time));
}

bool inputs_link_ready(void)
{
	return atomic_get(&link_ready);
}
