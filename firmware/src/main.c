/*
 * Porte-clé horaires : affiche les prochains passages d'un favori.
 *
 * Pour l'instant, les horaires viennent de demo.c ; ils viendront de
 * l'iPhone plus tard. L'écran est redessiné chaque minute.
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include "demo.h"
#include "ui.h"

LOG_MODULE_REGISTER(app, CONFIG_APP_LOG_LEVEL);

int main(void)
{
	int err = ui_init();

	if (err) {
		LOG_ERR("Écran indisponible (err %d)", err);
		return 0;
	}

	while (1) {
		err = ui_render(demo_current());
		if (err) {
			LOG_ERR("Écriture écran impossible (err %d)", err);
		}

		k_sleep(K_MINUTES(1));
		demo_tick();
	}

	return 0;
}
