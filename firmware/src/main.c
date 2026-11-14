/*
 * Porte-clé horaires : affiche les prochains passages reçus de l'iPhone.
 *
 * Les entrées (Bluetooth, boutons, chargeur) deviennent des événements
 * (events.h), traités ici dans le thread main. Après chaque événement, et à
 * chaque changement de minute (décompte et heure), on redessine l'écran :
 * view.c calcule quoi montrer, ui_render() ne rafraîchit l'e-ink que si
 * quelque chose a changé.
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include "clock.h"
#include "events.h"
#include "favorites.h"
#include "inputs.h"
#include "power/battery.h"
#include "power/charger.h"
#include "power/report.h"
#include "power/sleep.h"
#include "ui/ui.h"
#include "view.h"

LOG_MODULE_REGISTER(app, CONFIG_APP_LOG_LEVEL);

static void on_button(enum app_event evt)
{
	view_button_pressed();

	if (evt == EVT_NEXT) {
		favorites_next();
	} else {
		favorites_prev();
	}
}

/* Les deux boutons tenus 10 s : oublier l'iPhone et le confirmer à l'écran */
static void on_forget(void)
{
	inputs_forget_phone();
	view_phone_forgotten();
}

static void on_data(void)
{
	if (inputs_take_data()) {
		view_data_received();
	}
}

static void handle_event(enum app_event evt)
{
	switch (evt) {
	case EVT_DATA:
		on_data();
		break;
	case EVT_TIME:
		inputs_take_time();
		break;
	case EVT_NEXT:
	case EVT_PREV:
		on_button(evt);
		break;
	case EVT_CHARGE:
		battery_set_charging(charger_is_charging());
		break;
	case EVT_FORGET:
		on_forget();
		break;
	case EVT_LINK: /* rien à faire : view_build() lit l'état de la liaison */
		break;
	}
}

/* Diagnostic de consommation à la place des horaires, une fois par minute */
static void render_power_report(void)
{
	char text[POWER_REPORT_LEN];

	if (power_report_take(text, sizeof(text))) {
		ui_render_text(text);
	}
}

static void render(void)
{
	struct ui_view view;

	if (IS_ENABLED(CONFIG_APP_POWER_REPORT)) {
		render_power_report();
		return;
	}

	view_build(&view);
	ui_render(&view);
}

static void start(void)
{
	int err;

	sleep_unused_parts();

	err = ui_init();
	if (err) {
		LOG_ERR("Écran indisponible (err %d)", err);
	}

	err = charger_init();
	if (err) {
		LOG_ERR("État du chargeur illisible (err %d)", err);
	}

	err = inputs_init();
	if (err) {
		LOG_ERR("Bluetooth indisponible (err %d)", err);
	}

	if (IS_ENABLED(CONFIG_APP_POWER_REPORT)) {
		power_report_init();
	}
}

int main(void)
{
	enum app_event evt;

	start();

	while (1) {
		render();
		if (events_wait(&evt, K_MSEC(clock_ms_to_next_minute())) == 0) {
			handle_event(evt);
		}
	}

	return 0;
}
