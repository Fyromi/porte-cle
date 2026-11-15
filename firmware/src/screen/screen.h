/*
 * Affichage e-ink : ce que l'application en voit. Elle remplit une
 * struct screen_view (view.c), screen_render() dessine et rafraîchit l'écran
 * seulement si le contenu a changé.
 */

#ifndef SCREEN_H_
#define SCREEN_H_

#include <stdbool.h>
#include <stdint.h>

#include "transit/transit.h"

/* Tout ce qu'il faut pour dessiner un écran */
struct screen_view {
	const struct transit_board *board; /* NULL : rien à afficher */
	bool empty_list;               /* board NULL car la liste du serveur est vide */
	int16_t next_min[2];           /* minutes avant les 2 prochains passages */
	char time[6];                  /* heure actuelle "HH:MM" */
	bool connected;                /* iPhone connecté, notifications actives */
	bool stale;                    /* dernier message trop ancien */
	bool night;                    /* nuit : "Bonne nuit", écran figé */
	bool charging;                 /* recharge : "En charge" sur tout l'écran */
	bool forgotten;                /* iPhone oublié : confirmation sur tout l'écran */
	int8_t battery;                /* batterie en %, négatif si inconnue */
};

int screen_init(void);

/* Redessine l'écran, seulement si le contenu a changé */
int screen_render(const struct screen_view *view);

#endif /* SCREEN_H_ */
