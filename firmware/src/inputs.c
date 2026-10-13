#include "inputs.h"
#include "ble/ancs_link.h"
#include "events.h"

#include <zephyr/input/input.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(inputs, CONFIG_APP_LOG_LEVEL);

/* Thread Bluetooth : pour l'instant on regarde juste ce qui arrive */
static void on_message(const char *msg)
{
	LOG_INF("Notification : %s", msg);
}

/* Thread Bluetooth */
static void on_link_ready(bool ready)
{
	LOG_INF("iPhone %s", ready ? "prêt" : "absent");
}

static const struct ancs_link_cb link_cb = {
	.message = on_message,
	.ready = on_link_ready,
};

/* Thread input (boutons, anti-rebond fait par le driver gpio-keys) */
static void on_input(struct input_event *evt, void *user_data)
{
	/* value == 1 : bouton enfoncé (0 : relâché) */
	if (evt->type != INPUT_EV_KEY || evt->value != 1) {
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
