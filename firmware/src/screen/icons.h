/*
 * Pictogrammes d'état (interne au dossier screen/) : Bluetooth barré, nuage
 * barré, pile vide. Chacun est dessiné avec son coin haut gauche en (x, y).
 */

#ifndef SCREEN_ICONS_H_
#define SCREEN_ICONS_H_

#include <stdint.h>

#define ICON_NO_BT_WIDTH  14
#define ICON_NO_BT_HEIGHT 16

#define ICON_NO_DATA_WIDTH  22
#define ICON_NO_DATA_HEIGHT 16

#define ICON_BATTERY_WIDTH  10
#define ICON_BATTERY_HEIGHT 18

/* iPhone absent */
void icon_no_bluetooth(int16_t x, int16_t y);

/* Plus de données du serveur */
void icon_no_data(int16_t x, int16_t y);

/* Batterie presque vide (pile debout) */
void icon_battery_empty(int16_t x, int16_t y);

#endif /* SCREEN_ICONS_H_ */
