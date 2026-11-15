/* Minutes avant les prochains passages, à partir des heures reçues (voir transit.h) */

#include "transit.h"

/* Sans Zephyr ici (testable sur PC) ; SEC_PER_DAY est déjà un nom de Zephyr */
#define DAY_SEC (24 * 3600)

/* Secondes avant le passage (minutes depuis minuit), passage de minuit compris */
static int32_t seconds_until(uint16_t departure_min, int32_t now_sec)
{
	int32_t diff = departure_min * 60 - now_sec;

	if (diff < -DAY_SEC / 2) {
		diff += DAY_SEC;
	} else if (diff > DAY_SEC / 2) {
		diff -= DAY_SEC;
	}

	return diff;
}

void transit_next_minutes(const struct transit_board *board, int32_t now_sec, int16_t minutes[2])
{
	uint8_t found = 0;

	minutes[0] = TRANSIT_NO_DEPARTURE;
	minutes[1] = TRANSIT_NO_DEPARTURE;

	for (uint8_t i = 0; i < board->departure_count && found < 2; i++) {
		int32_t left = seconds_until(board->departures[i], now_sec);

		if (left >= 0) {
			minutes[found++] = (int16_t)(left / 60);
		}
	}
}
