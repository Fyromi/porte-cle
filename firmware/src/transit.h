/*
 * Horaires d'un favori : une ligne, un arrêt, une direction, et les minutes
 * avant les deux prochains passages.
 */

#ifndef TRANSIT_H_
#define TRANSIT_H_

#include <stdint.h>

#define TRANSIT_LINE_LEN 7
#define TRANSIT_STOP_LEN 25
#define TRANSIT_DIR_LEN  25

/* Pas de passage connu */
#define TRANSIT_NO_DEPARTURE (-1)

struct transit_fav {
	char line[TRANSIT_LINE_LEN];
	char stop[TRANSIT_STOP_LEN];
	char direction[TRANSIT_DIR_LEN];
	int16_t minutes[2];
};

#endif /* TRANSIT_H_ */
