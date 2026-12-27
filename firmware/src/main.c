/*
 * Porte-clé horaires : affiche les prochains passages reçus de l'iPhone.
 *
 * Les entrées (Bluetooth, boutons, chargeur) deviennent des événements
 * (events.h), traités ici dans le thread main. Après chaque événement, et à
 * chaque changement de minute (décompte et heure), on redessine l'écran :
 * view.c calcule quoi montrer, screen_render() ne rafraîchit l'e-ink que si
 * quelque chose a changé.
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/reboot.h>

#include "clock.h"
#include "events.h"
#include "boards.h"
#include "inputs.h"
#include "power/battery.h"
#include "power/charger.h"
#include "power/sleep.h"
#include "screen/screen.h"
#include "view.h"

LOG_MODULE_REGISTER(app, CONFIG_APP_LOG_LEVEL);

static void on_button(enum app_event evt)
{
	view_button_pressed();

	if (evt == EVT_NEXT) {
		boards_next();
	} else {
		boards_prev();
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
	case EVT_RESTART:
		LOG_INF("Redemarrage demande");
		sys_reboot(SYS_REBOOT_COLD);
		break;
	case EVT_LINK: /* rien à faire : view_build() lit l'état de la liaison */
		break;
	}
}

static void render(void)
{
	struct screen_view view;

	view_build(&view);
	screen_render(&view);
}

static void start(void)
{
	int err;

	sleep_unused_parts();

	err = screen_init();
	if (err) {
		LOG_ERR("Écran indisponible (err %d)", err);
	}

	// je l'ai deja evoqué mais en gros si le screen init fail tu ne fais aucune action pour le gérer et en plus tu continues à faire tourner ton programme alors que l'écran est indisponible. Se qui pourrait conduire a des crashs ou des comportements indésirables. Il faut soit arrêter le programme soit faire un fallback pour continuer à fonctionner sans écran.
	err = charger_init();
	if (err) {
		LOG_ERR("État du chargeur illisible (err %d)", err);
	}

	// Pareil pour l'état du chargeur et la fonction en dessous
	err = inputs_init();
	if (err) {
		LOG_ERR("Bluetooth indisponible (err %d)", err);
	}
}

int main(void)
{
	enum app_event evt;

	start();

	while (1) {
		render();
		if (events_wait(&evt, K_MSEC(clock_ms_to_next_minute())) == 0) {
			handle_event(evt); // ton main ne devrais pas gerer les events ou autres, il devrais juste schduler chacun de tes modules et chacun de tes modules devrais gerer ses propres events. Ton main ne devrais pas etre un gros switch case qui gere tout, il devrais juste etre un scheduler.
		}
	}

	return 0;
}
