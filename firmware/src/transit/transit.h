/*
 * Horaires reçus du serveur, toute la liste des favoris dans un message :
 *
 *   PC2;HH:MM:SS;ligne|arret|direction|HH:MM,HH:MM,...;ligne|...
 *
 *   - "PC2;"     : marqueur + version du format
 *   - HH:MM:SS   : heure du serveur à l'envoi (recale l'horloge et permet
 *                  d'ignorer un message plus ancien que le dernier reçu)
 *   - un favori  : 4 champs séparés par '|', les favoris séparés par ';'
 *   - HH:MM,...  : prochains passages, dans l'ordre (6 au plus, "-" si aucun)
 *
 * Le porte-clé calcule lui-même "dans N min" à partir de son horloge.
 */

#ifndef TRANSIT_H_
#define TRANSIT_H_

#include <stdbool.h>
#include <stdint.h>

#define TRANSIT_PREFIX "PC2;"

#define TRANSIT_MAX_FAVS       10
#define TRANSIT_MAX_DEPARTURES 6
#define TRANSIT_LINE_LEN       7
#define TRANSIT_STOP_LEN       25
#define TRANSIT_DIR_LEN        25

/* Valeur de transit_next_minutes() quand il n'y a pas de passage connu */
#define TRANSIT_NO_DEPARTURE (-1)

struct transit_fav {
	char line[TRANSIT_LINE_LEN];
	char stop[TRANSIT_STOP_LEN];
	char direction[TRANSIT_DIR_LEN];
	uint16_t departures[TRANSIT_MAX_DEPARTURES]; /* minutes depuis minuit */
	uint8_t departure_count;
};

/* Un message : toute la liste des favoris */
struct transit_update {
	int32_t clock_sec; /* heure du serveur à l'envoi, secondes depuis minuit */
	uint8_t count;     /* nombre de favoris */
	struct transit_fav favs[TRANSIT_MAX_FAVS];
};

/* Le message vient-il de notre serveur ? */
bool transit_is_payload(const char *msg);

/* Remplit out à partir du message. Renvoie 0, ou une erreur négative. */
int transit_parse(const char *msg, struct transit_update *out);

/* Même favori (même ligne, arrêt et direction) ? */
bool transit_same_fav(const struct transit_fav *a, const struct transit_fav *b);

/*
 * Minutes avant les 2 prochains passages pas encore partis à now_sec
 * (secondes depuis minuit), ou TRANSIT_NO_DEPARTURE. Dans departures.c.
 */
void transit_next_minutes(const struct transit_fav *fav, int32_t now_sec, int16_t minutes[2]);

#endif /* TRANSIT_H_ */
