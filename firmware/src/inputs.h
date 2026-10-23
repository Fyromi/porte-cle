/*
 * Entrées de l'application : Bluetooth (horaires, état de l'iPhone) et
 * boutons. Chacune est transformée en événement (voir events.h).
 */

#ifndef INPUTS_H_
#define INPUTS_H_

#include <stdbool.h>

/* Démarre le Bluetooth */
int inputs_init(void);

/*
 * Sur EVT_DATA : remplace la liste des favoris et recale l'horloge.
 * Renvoie true si le message a été pris (pas plus ancien que le dernier).
 */
bool inputs_take_data(void);

/* Sur EVT_TIME : règle l'horloge sur l'heure reçue de l'iPhone */
void inputs_take_time(void);

/* iPhone connecté et notifications actives ? */
bool inputs_link_ready(void);

#endif /* INPUTS_H_ */
