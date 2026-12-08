#include "events.h"
#include "transit/transit.h"

#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(events, CONFIG_APP_LOG_LEVEL);

/*
 * Assez de place pour une liste complète de panneaux arrivée d'un coup (un
 * événement par panneau), plus quelques autres (boutons, liaison, heure...).
 */
#define EVENT_QUEUE_LEN (TRANSIT_MAX_BOARDS + 7) // une liste complète d'un coup, plus les boutons

K_MSGQ_DEFINE(event_q, sizeof(enum app_event), EVENT_QUEUE_LEN, 4);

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
