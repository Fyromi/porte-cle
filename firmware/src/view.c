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
	last_data_ms = k_uptime_get();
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

	if (view->board != NULL) {
		transit_next_minutes(view->board, clock_now(), view->next_min);
	}

	clock_format(view->time, sizeof(view->time));
}
