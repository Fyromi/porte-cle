/*
 * Porte-clé horaires : affiche les prochains passages d'un favori.
 *
 * Pour l'instant, les horaires viennent de demo.c ; ils viendront de
 * l'iPhone plus tard. Les boutons (inputs.c) deviennent des événements
 * (events.h), traités ici. L'écran est redessiné après chaque événement et
 * chaque minute.
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include "demo.h"
#include "events.h"
#include "inputs.h"
#include "ui/ui.h"

LOG_MODULE_REGISTER(app, CONFIG_APP_LOG_LEVEL);

#define MINUTE_MS (60 * 1000)

static void handle_event(enum app_event evt)
{
	if (evt == EVT_NEXT) {
		demo_next();
	} else {
		demo_prev();
	}
}

int main(void)
{
	int64_t next_tick = k_uptime_get() + MINUTE_MS;
	enum app_event evt;
	int err = ui_init();

	if (err) {
		LOG_ERR("Écran indisponible (err %d)", err);
		return 0;
	}

	err = inputs_init();
	if (err) {
		LOG_ERR("Bluetooth indisponible (err %d)", err);
	}

	while (1) {
		err = ui_render(demo_current());
		if (err) {
			LOG_ERR("Écriture écran impossible (err %d)", err);
		}

		if (events_wait(&evt, K_TIMEOUT_ABS_MS(next_tick)) == 0) {
			handle_event(evt);
		} else {
			demo_tick();
			next_tick += MINUTE_MS;
		}
	}

	return 0;
}
