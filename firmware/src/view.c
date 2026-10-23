#include "view.h"
#include "clock.h"
#include "favorites.h"
#include "inputs.h"
#include "transit/transit.h"

#include <zephyr/kernel.h>

static int64_t last_data_ms;
static bool has_live_data;

void view_data_received(void)
{
	has_live_data = true;
	last_data_ms = k_uptime_get();
}

/* Plus de message du serveur depuis CONFIG_APP_STALE_TIMEOUT_SEC ? */
static bool is_stale(void)
{
	return has_live_data &&
	       k_uptime_get() - last_data_ms > CONFIG_APP_STALE_TIMEOUT_SEC * 1000LL;
}

void view_build(struct ui_view *view)
{
	*view = (struct ui_view){
		.fav = favorites_current(),
		.connected = inputs_link_ready(),
		.stale = is_stale(),
	};

	if (view->fav != NULL) {
		transit_next_minutes(view->fav, clock_now(), view->next_min);
	}

	clock_format(view->time, sizeof(view->time));
}
