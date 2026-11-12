/*
 * Boutons : l'utilisateur appuie sur chacun (les logs le confirment au fur
 * et à mesure).
 */

#include "report.h"
#include "tests.h"

#include <zephyr/input/input.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/atomic.h>

LOG_MODULE_REGISTER(buttons, LOG_LEVEL_INF);

#define WAIT_MS 20000

enum {
	BTN_NEXT,
	BTN_PREV,
};

static K_SEM_DEFINE(pressed, 0, 1);
static atomic_t seen;

static void on_input(struct input_event *evt, void *user_data)
{
	if (evt->type != INPUT_EV_KEY || !evt->value) {
		return;
	}

	if (evt->code == INPUT_KEY_RIGHT) {
		atomic_set_bit(&seen, BTN_NEXT);
		LOG_INF("Bouton Suivant appuye");
	} else if (evt->code == INPUT_KEY_LEFT) {
		atomic_set_bit(&seen, BTN_PREV);
		LOG_INF("Bouton Precedent appuye");
	}

	k_sem_give(&pressed);
}
INPUT_CALLBACK_DEFINE(NULL, on_input, NULL);

static bool both_seen(void)
{
	return atomic_test_bit(&seen, BTN_NEXT) && atomic_test_bit(&seen, BTN_PREV);
}

void test_buttons(void)
{
	int64_t end = k_uptime_get() + WAIT_MS;

	LOG_INF(">>> Appuie sur Suivant puis sur Precedent (%d s)", WAIT_MS / 1000);
	atomic_clear(&seen);
	while (!both_seen() && k_uptime_get() < end) {
		(void)k_sem_take(&pressed, K_MSEC(end - k_uptime_get()));
	}

	report("Bouton Suivant", atomic_test_bit(&seen, BTN_NEXT),
	       atomic_test_bit(&seen, BTN_NEXT) ? "OK (D4)" : "aucun appui vu (D4)");
	report("Bouton Precedent", atomic_test_bit(&seen, BTN_PREV),
	       atomic_test_bit(&seen, BTN_PREV) ? "OK (D5)" : "aucun appui vu (D5)");
}

void buttons_wait_next(void)
{
	atomic_clear_bit(&seen, BTN_NEXT);
	while (!atomic_test_bit(&seen, BTN_NEXT)) {
		(void)k_sem_take(&pressed, K_FOREVER);
	}
}
