/*
 * Écrans "message" qui prennent tout l'écran (interne au dossier ui/) :
 * attente des premiers horaires, recharge en cours, nuit.
 */

#ifndef UI_NOTICE_H_
#define UI_NOTICE_H_

#include <stdbool.h>
#include <stdint.h>

/* "En attente des horaires..." (rien reçu encore), Bluetooth barré si l'iPhone est absent */
void notice_waiting(bool connected, int16_t width);

/* "En charge" */
void notice_charging(int16_t width);

/* "Bonne nuit" et l'heure de reprise (CONFIG_APP_NIGHT_END) */
void notice_night(int16_t width);

#endif /* UI_NOTICE_H_ */
