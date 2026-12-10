/*
 * Pictogrammes d'état (interne au dossier screen/) : Bluetooth barré, nuage
 * barré, pile vide. Chacun est dessiné avec son coin haut gauche en (x, y).
 */

#ifndef SCREEN_ICONS_H_
#define SCREEN_ICONS_H_

#include <stdint.h>

#define ICON_NO_BT_WIDTH  14 // la rune et sa barre, sans déborder sur l'arrêt
#define ICON_NO_BT_HEIGHT 16 // hauteur de la petite police : aligné avec l'heure qu'il remplace

#define ICON_NO_DATA_WIDTH  22 // un nuage est plus large que haut
#define ICON_NO_DATA_HEIGHT 16 // même hauteur que l'heure qu'il remplace

#define ICON_BATTERY_WIDTH  10 // tient entre les deux passages
#define ICON_BATTERY_HEIGHT 18 // un peu plus haute que le texte, pour qu'on la remarque

/* iPhone absent */
void icon_no_bluetooth(int16_t x, int16_t y);

/* Plus de données du serveur */
void icon_no_data(int16_t x, int16_t y);

/* Batterie presque vide (pile debout) */
void icon_battery_empty(int16_t x, int16_t y);

#endif /* SCREEN_ICONS_H_ */
