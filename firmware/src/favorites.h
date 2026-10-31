/*
 * Favoris reçus du serveur et favori affiché.
 *
 * Le serveur envoie une notification par favori ("i/n", voir transit.h) : la
 * liste est une suite de cases numérotées. Le message "i/n" remplit la case i
 * et fixe la liste à n favoris (les cases en trop sont vidées). "0/0" vide
 * toute la liste.
 * À utiliser depuis un seul thread (main).
 */

#ifndef FAVORITES_H_
#define FAVORITES_H_

#include <stdbool.h>

#include "transit/transit.h"

/*
 * Range un favori reçu. Renvoie false s'il est ignoré : plus ancien que celui
 * déjà dans sa case, ou reste d'une ancienne liste (notification restée sur
 * l'iPhone pendant une absence).
 */
bool favorites_apply(const struct transit_update *update);

void favorites_next(void);
void favorites_prev(void);

/* Le serveur a annoncé une liste vide ("0/0") ? (sinon : rien reçu, ou une liste) */
bool favorites_list_empty(void);

/* Favori affiché, ou NULL si aucun n'est encore arrivé */
const struct transit_fav *favorites_current(void);

#endif /* FAVORITES_H_ */
