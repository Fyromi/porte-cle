/*
 * Mise en page de l'écran (interne au dossier ui/).
 *
 *   +--------------------------------------------+
 *   | (1)  Chateau de Vincennes                  |  logo + direction
 *   |============================================|
 *   |      2 min          |      4 min           |  2 prochains passages
 *   |                                            |
 *   | Nation                             17:18   |  arrêt + heure
 *   +--------------------------------------------+
 *
 * L'heure est remplacée par un symbole Bluetooth barré si l'iPhone n'est pas
 * connecté, ou par un nuage barré s'il n'y a plus de données depuis
 * CONFIG_APP_STALE_TIMEOUT_SEC (7 min par défaut).
 *
 * Avant les premiers horaires : "En attente des horaires...".
 */

#ifndef UI_SCREEN_H_
#define UI_SCREEN_H_

#include "ui.h"

/* Dessine la vue dans le framebuffer (sans l'envoyer à l'écran) */
void screen_draw(const struct ui_view *view);

#endif /* UI_SCREEN_H_ */
