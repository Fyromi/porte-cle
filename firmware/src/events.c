#include "events.h"

#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(events, CONFIG_APP_LOG_LEVEL);

/*
 * Assez de place pour une liste complète de favoris arrivée d'un coup
 * (TRANSIT_MAX_FAVS = 25, un événement par favori), plus les boutons.
 */
K_MSGQ_DEFINE(event_q, sizeof(enum app_event), 32, 4);

void events_post(enum app_event evt)
{
	if (k_msgq_put(&event_q, &evt, K_NO_WAIT)) {
		LOG_WRN("File d'événements pleine, événement %d perdu", evt);
	}
}

int events_wait(enum app_event *evt, k_timeout_t timeout)
{
	return k_msgq_get(&event_q, evt, timeout);
}
