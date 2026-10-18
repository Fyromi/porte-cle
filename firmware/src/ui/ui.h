/*
 * Affichage e-ink : ce que l'application en voit. Elle remplit une
 * struct ui_view (view.c), ui_render() dessine et rafraîchit l'écran
 * seulement si le contenu a changé.
 */

#ifndef UI_H_
#define UI_H_

#include <stdbool.h>
#include <stdint.h>

#include "transit/transit.h"

/* Tout ce qu'il faut pour dessiner un écran */
struct ui_view {
	const struct transit_fav *fav; /* NULL : rien à afficher */
	bool connected;                /* iPhone connecté, notifications actives */
};

int ui_init(void);

/* Redessine l'écran, seulement si le contenu a changé */
int ui_render(const struct ui_view *view);

#endif /* UI_H_ */
