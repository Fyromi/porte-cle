/*
 * Favoris reçus du serveur et favori affiché. Chaque message remplace toute
 * la liste (format PC2, voir transit.h).
 * À utiliser depuis un seul thread (main).
 */

#ifndef FAVORITES_H_
#define FAVORITES_H_

#include <stdbool.h>

#include "transit/transit.h"

/*
 * Remplace la liste. Renvoie false si le message est ignoré : plus ancien que
 * le dernier reçu (notification restée sur l'iPhone pendant une absence).
 */
bool favorites_apply(const struct transit_update *update);

void favorites_next(void);
void favorites_prev(void);

/* Favori affiché, ou NULL si aucun n'est encore arrivé */
const struct transit_fav *favorites_current(void);

#endif /* FAVORITES_H_ */
