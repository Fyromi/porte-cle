/*
 * File d'événements de l'application, traitée par le thread main.
 * events_post() peut être appelée depuis n'importe quel thread.
 */

#ifndef EVENTS_H_
#define EVENTS_H_

#include <zephyr/kernel.h>

enum app_event {
	EVT_DATA,    /* nouveaux horaires reçus */
	EVT_NEXT,    /* bouton : panneau suivant */
	EVT_PREV,    /* bouton : panneau précédent */
	EVT_LINK,    /* iPhone connecté / déconnecté */
	EVT_TIME,    /* heure reçue de l'iPhone */
	EVT_CHARGE,  /* début ou fin de la recharge */
	EVT_FORGET,  /* les deux boutons tenus 10 s : oublier l'iPhone */
	EVT_RESTART, /* les deux boutons tenus 3 s puis relâchés : redémarrer */
};

void events_post(enum app_event evt);

/* Attend un événement. Renvoie 0, ou -EAGAIN si rien avant timeout. */
int events_wait(enum app_event *evt, k_timeout_t timeout);

#endif /* EVENTS_H_ */
