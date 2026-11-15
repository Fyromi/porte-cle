/*
 * Jauge de batterie (interne au dossier screen/) : un trait vertical qui
 * raccourcit par les deux bouts avec la charge, jusqu'à un point vers 5 %,
 * puis une pile vide en dessous.
 */

#ifndef SCREEN_GAUGE_H_
#define SCREEN_GAUGE_H_

#include <stdint.h>

/* Jauge centrée sur x, entre top et bottom. percent négatif (inconnu) : trait plein. */
void gauge_draw_battery(int8_t percent, int16_t x, int16_t top, int16_t bottom);

#endif /* SCREEN_GAUGE_H_ */
