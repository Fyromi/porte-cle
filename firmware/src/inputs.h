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
 * Sur EVT_DATA : range les horaires reçus dans les panneaux et recale
 * l'horloge. Renvoie true si au moins un message a été pris (pas trop ancien).
 */
bool inputs_take_data(void);

/* Sur EVT_TIME : règle l'horloge sur l'heure reçue de l'iPhone */
void inputs_take_time(void);

/* Sur EVT_FORGET : oublie l'iPhone appairé */
void inputs_forget_phone(void);

/* iPhone connecté et notifications actives ? */
bool inputs_link_ready(void);

#endif /* INPUTS_H_ */
