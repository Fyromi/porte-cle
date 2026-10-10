/*
 * Horaires de démonstration, en attendant de les recevoir de l'iPhone :
 * quelques favoris en dur dont les passages se rapprochent chaque minute.
 */

#ifndef DEMO_H_
#define DEMO_H_

#include "transit/transit.h"

/* Une minute de plus : chaque passage se rapproche (et revient au départ) */
void demo_tick(void);

void demo_next(void);
void demo_prev(void);

const struct transit_fav *demo_current(void);

#endif /* DEMO_H_ */
