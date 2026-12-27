#include "view.h"
#include "clock.h"
#include "boards.h"
#include "inputs.h"
#include "power/battery.h"
#include "power/charger.h"
#include "transit/transit.h"

#include <zephyr/kernel.h>

/* La nuit, un appui sur un bouton affiche les horaires pendant ce temps */
#define NIGHT_PEEK_MS (60 * 1000) // une minute pour jeter un œil, puis l'écran se fige à nouveau

/* Durée de la confirmation « Appairage en cours » */
#define FORGOTTEN_SHOW_MS (15 * 1000) // le temps de lire le message

static int64_t last_data_ms;
static bool has_live_data;
static int64_t night_peek_until_ms;
static int64_t forgotten_until_ms;

void view_data_received(void)
{
	has_live_data = true;
	last_data_ms = k_uptime_get(); // quel est la plage de valeur possible retrournée par k_uptime_get() ? j'y vois un int quand tu proposes un int64_t..
}

void view_button_pressed(void)
{
	night_peek_until_ms = k_uptime_get() + NIGHT_PEEK_MS;
}

void view_phone_forgotten(void)
{
	forgotten_until_ms = k_uptime_get() + FORGOTTEN_SHOW_MS;
}

/* Plus de message du serveur depuis CONFIG_APP_STALE_TIMEOUT_SEC ? */
static bool is_stale(void)
{
	return has_live_data &&
	       k_uptime_get() - last_data_ms > CONFIG_APP_STALE_TIMEOUT_SEC * 1000LL;
}

static bool is_night(void)
{
	return clock_in_window(CONFIG_APP_NIGHT_START, CONFIG_APP_NIGHT_END) &&
	       k_uptime_get() > night_peek_until_ms;
}

void view_build(struct screen_view *view)
{
	// prefere plutot ecrire view->board = boards_current(); plus lisible et plus facile a maintenir.
	*view = (struct screen_view){
		.board = boards_current(),
		.empty_list = boards_list_empty(),
		.connected = inputs_link_ready(),
		.stale = is_stale(),
		.night = is_night(),
		.forgotten = k_uptime_get() < forgotten_until_ms,
		.battery = battery_percent(),
		.charging = charger_is_charging(),
	};
	// D'ailleurs je n'aime pas du tout la facon dont tu as construit ton projet et tes view. Ta view ne dois jamais au grand jamais venir executer du code. Elle doit simplement recuperer des valeurs deja disponnible.
	// Grosso modo si on prend l'exemple de la batterie, ton module batterie devrait produire au moins 3 valeurs une qui est le pourcentage de la batterie, une seconde qui est l'état de charge de la batterie et une troisieme qui est la validité des infos recuprer. Chacun de tes modules se doivent etre independant et autonome.

	if (view->board != NULL) {
		transit_next_minutes(view->board, clock_now(), view->next_min);
	}
	// Je ne l'ai pas encore évoqué mais prend aussi l'habitude d'ecrire tes else même vide en expliquant dans un commentaire pourquoi il est vide. Ca rend ton code plus lisible et plus facile à maintenir.
	// else {
	//   J'aime le chocolat
	// }

	clock_format(view->time, sizeof(view->time));
}
