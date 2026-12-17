/*
 * Écrans "message" qui prennent tout l'écran (interne au dossier screen/) :
 * attente des premiers horaires, recharge en cours, iPhone oublié, nuit.
 */

#ifndef SCREEN_NOTICE_H_
#define SCREEN_NOTICE_H_

#include <stdbool.h>
#include <stdint.h>

/*
 * Pas de panneau à montrer : "En attente des horaires..." (rien reçu encore)
 * ou "Aucun panneau a afficher" (liste vide). Bluetooth barré si l'iPhone
 * est absent.
 */
void notice_waiting(bool empty_list, bool connected, int16_t width);

/* "En charge" */
void notice_charging(int16_t width);

/* "Appairage en cours" : l'iPhone vient d'être oublié */
void notice_forgotten(int16_t width);

/* "Bonne nuit" et l'heure de reprise (CONFIG_APP_NIGHT_END) */
void notice_night(int16_t width);

#endif /* SCREEN_NOTICE_H_ */
