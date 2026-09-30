/*
 * Horaires de démonstration, en attendant de les recevoir de l'iPhone :
 * quelques favoris en dur dont les passages se rapprochent chaque minute.
 */

#ifndef DEMO_H_
#define DEMO_H_

#include "transit.h"

/* Une minute de plus : chaque passage se rapproche (et revient au départ) */
void demo_tick(void);

const struct transit_fav *demo_current(void);

#endif /* DEMO_H_ */
