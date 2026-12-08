/*
 * Horaires reçus du serveur : une notification par panneau.
 *
 *   PC3;HH:MM:SS;i/n;ligne|arret|direction|HH:MM,HH:MM,...
 *
 *   - "PC3;"     : marqueur + version du format
 *   - HH:MM:SS   : heure du serveur à l'envoi (recale l'horloge et permet
 *                  d'ignorer un message plus ancien que le dernier reçu)
 *   - i/n        : panneau i (1 à n) d'une liste de n panneaux (25 au plus) ;
 *                  "0/0" : la liste est vide, le message s'arrête là
 *                  (PC3;HH:MM:SS;0/0)
 *   - panneau    : 4 champs séparés par '|'
 *   - HH:MM,...  : prochains passages, dans l'ordre (6 au plus, "-" si aucun)
 *
 * Une notification par panneau : iOS coupe le texte d'une notification vers
 * 256 caractères, une liste complète n'y tiendrait pas. Le porte-clé calcule
 * lui-même "dans N min" à partir de son horloge.
 */

#ifndef TRANSIT_H_
#define TRANSIT_H_

#include <stdbool.h>
#include <stdint.h>

#define TRANSIT_PREFIX "PC3;"

#define TRANSIT_MAX_BOARDS       25 // assez pour tous les trajets, mémoire réservée d'avance
#define TRANSIT_MAX_DEPARTURES 6 // le serveur renvoie la suite quand il n'en reste que 2
#define TRANSIT_LINE_LEN       7 // « RER A », « M14 » : 6 caractères et la fin de chaîne
#define TRANSIT_STOP_LEN       25 // 24 caractères, la largeur de l'écran en petite police
#define TRANSIT_DIR_LEN        25 // pareil que l'arrêt

/* Valeur de transit_next_minutes() quand il n'y a pas de passage connu */
#define TRANSIT_NO_DEPARTURE (-1)

struct transit_board {
	char line[TRANSIT_LINE_LEN];
	char stop[TRANSIT_STOP_LEN];
	char direction[TRANSIT_DIR_LEN];
	uint16_t departures[TRANSIT_MAX_DEPARTURES]; /* minutes depuis minuit */
	uint8_t departure_count;
};

/* Un message : un panneau et sa place dans la liste */
struct transit_update {
	int32_t clock_sec; /* heure du serveur à l'envoi, secondes depuis minuit */
	uint8_t index;     /* place du panneau, à partir de 0 */
	uint8_t count;     /* nombre de panneaux de la liste (0 : liste vide, pas de panneau) */
	struct transit_board board;
};

/* Le message vient-il de notre serveur ? */
bool transit_is_payload(const char *msg);

/* Remplit out à partir du message. Renvoie 0, ou une erreur négative. */
int transit_parse(const char *msg, struct transit_update *out);

/* Même panneau (même ligne, arrêt et direction) ? */
bool transit_same_board(const struct transit_board *a, const struct transit_board *b);

/*
 * Minutes avant les 2 prochains passages pas encore partis à now_sec
 * (secondes depuis minuit), ou TRANSIT_NO_DEPARTURE. Dans departures.c.
 */
void transit_next_minutes(const struct transit_board *board, int32_t now_sec, int16_t minutes[2]);

#endif /* TRANSIT_H_ */
