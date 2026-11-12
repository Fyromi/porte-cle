/*
 * Firmware de diagnostic du porte-clé : vérifie que rien n'est cramé ni mal
 * branché. Les résultats sortent dans les logs (port série USB), le bilan
 * aussi sur l'écran. Mode d'emploi : README.md.
 */

#include "report.h"
#include "tests.h"

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/reboot.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

/* Le temps d'ouvrir le terminal série après le flash */
#define START_DELAY_SEC 8

static void run_tests(void)
{
	bool screen_ok;

	LOG_INF("========== Diagnostic du porte-cle ==========");

	screen_ok = test_screen_wires() && test_screen_display();

	screen_message("Test des boutons :", "appuie sur les 2");
	test_buttons();

	screen_message("Mesures en cours...", "(voir les logs)");
	test_power();
	test_board();
	test_radio();

	LOG_INF("========== Resultat : %d/%d OK ==========",
		report_total() - report_failures(), report_total());
	if (!screen_ok) {
		LOG_WRN("Ecran non teste en entier : corriger d'abord ses fils");
	}
	screen_summary();
}

int main(void)
{
	LOG_INF("Diagnostic dans %d s...", START_DELAY_SEC);
	k_sleep(K_SECONDS(START_DELAY_SEC));

	run_tests();

	LOG_INF("Appuie sur Suivant pour relancer (la carte redemarre)");
	buttons_wait_next();
	sys_reboot(SYS_REBOOT_COLD);
	return 0;
}
