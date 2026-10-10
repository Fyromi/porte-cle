/*
 * Affichage e-ink : un favori et ses deux prochains passages.
 */

#ifndef UI_H_
#define UI_H_

#include "transit/transit.h"

int ui_init(void);

/* Dessine le favori et rafraîchit l'écran */
int ui_render(const struct transit_fav *fav);

#endif /* UI_H_ */
