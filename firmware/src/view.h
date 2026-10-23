/*
 * Ce que l'écran doit montrer (struct ui_view), calculé à partir de l'état
 * de l'application : favori choisi, minutes restantes, heure, liaison,
 * données périmées.
 * À utiliser depuis un seul thread (main).
 */

#ifndef VIEW_H_
#define VIEW_H_

#include "ui/ui.h"

/* Des horaires viennent d'arriver (pour le nuage barré) */
void view_data_received(void);

void view_build(struct ui_view *view);

#endif /* VIEW_H_ */
