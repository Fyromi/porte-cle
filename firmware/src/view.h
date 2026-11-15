/*
 * Ce que l'écran doit montrer (struct screen_view), calculé à partir de l'état
 * de l'application : panneau choisi, minutes restantes, heure, liaison,
 * données périmées, nuit, batterie, recharge.
 * À utiliser depuis un seul thread (main).
 */

#ifndef VIEW_H_
#define VIEW_H_

#include "screen/screen.h"

/* Des horaires viennent d'arriver (pour le nuage barré) */
void view_data_received(void);

/* Un bouton vient d'être appuyé (la nuit : horaires affichés un moment) */
void view_button_pressed(void);

/* L'iPhone vient d'être oublié : confirmation à l'écran un moment */
void view_phone_forgotten(void);

void view_build(struct screen_view *view);

#endif /* VIEW_H_ */
