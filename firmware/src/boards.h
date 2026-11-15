/*
 * Panneaux reçus du serveur et panneau affiché.
 *
 * Le serveur envoie une notification par panneau ("i/n", voir transit.h) : la
 * liste est une suite de cases numérotées. Le message "i/n" remplit la case i
 * et fixe la liste à n panneaux (les cases en trop sont vidées). "0/0" vide
 * toute la liste.
 * À utiliser depuis un seul thread (main).
 */

#ifndef BOARDS_H_
#define BOARDS_H_

#include <stdbool.h>

#include "transit/transit.h"

/*
 * Range un panneau reçu. Renvoie false s'il est ignoré : plus ancien que celui
 * déjà dans sa case, ou reste d'une ancienne liste (notification restée sur
 * l'iPhone pendant une absence).
 */
bool boards_apply(const struct transit_update *update);

/*
 * À appeler une fois les messages reçus rangés : retrouve la case du panneau
 * affiché. S'il n'est pas (ou plus) là : la case choisie, ou la suivante
 * déjà reçue. Le premier panneau montré est retenu.
 */
void boards_select_shown(void);

void boards_next(void);
void boards_prev(void);

/* Le serveur a annoncé une liste vide ("0/0") ? (sinon : rien reçu, ou une liste) */
bool boards_list_empty(void);

/* Panneau affiché (lecture seule), ou NULL si aucun n'est encore arrivé */
const struct transit_board *boards_current(void);

#endif /* BOARDS_H_ */
