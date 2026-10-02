#include "inputs.h"
#include "events.h"

#include <zephyr/input/input.h>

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
