/*
 * Horaires reçus du serveur, toute la liste des favoris dans un message :
 *
 *   PC1;ligne|arret|direction|M1,M2;ligne|...
 *
 *   - "PC1;"     : marqueur + version du format
 *   - un favori  : 4 champs séparés par '|', les favoris séparés par ';'
 *   - M1,M2      : minutes avant les 2 prochains passages ("-" si aucun)
 */

#ifndef TRANSIT_H_
#define TRANSIT_H_

#include <stdbool.h>
#include <stdint.h>

#define TRANSIT_PREFIX "PC1;"

#define TRANSIT_MAX_FAVS       10
#define TRANSIT_LINE_LEN       7
#define TRANSIT_STOP_LEN       25
#define TRANSIT_DIR_LEN        25

/* Pas de passage connu */
#define TRANSIT_NO_DEPARTURE (-1)

struct transit_fav {
	char line[TRANSIT_LINE_LEN];
	char stop[TRANSIT_STOP_LEN];
	char direction[TRANSIT_DIR_LEN];
	int16_t minutes[2]; /* minutes avant les 2 prochains passages */
};

/* Un message : toute la liste des favoris */
struct transit_update {
	uint8_t count; /* nombre de favoris */
	struct transit_fav favs[TRANSIT_MAX_FAVS];
};

/* Le message vient-il de notre serveur ? */
bool transit_is_payload(const char *msg);

/* Remplit out à partir du message. Renvoie 0, ou une erreur négative. */
int transit_parse(const char *msg, struct transit_update *out);

/* Même favori (même ligne, arrêt et direction) ? */
bool transit_same_fav(const struct transit_fav *a, const struct transit_fav *b);

#endif /* TRANSIT_H_ */
