/*
 * Les tests, dans l'ordre où main.c les lance. Chacun écrit son résultat
 * avec report() (voir report.h).
 */

#ifndef TESTS_H_
#define TESTS_H_

#include <stdbool.h>

/* Fils de l'écran (BUSY, SPI, RST). true : on peut démarrer l'écran. */
bool test_screen_wires(void);

/* Démarre l'écran puis affiche noir, blanc et un cadre (à regarder) */
bool test_screen_display(void);

/* Message de 2 lignes sur l'écran (sans effet si l'écran n'a pas démarré) */
void screen_message(const char *line1, const char *line2);

/* Bilan sur l'écran */
void screen_summary(void);

void test_buttons(void);

/* Attend un appui sur Suivant */
void buttons_wait_next(void);

/* Alimentation 3,3 V, batterie, chargeur */
void test_power(void);

/* Température de la puce, flash externe */
void test_board(void);

/* Écoute des appareils Bluetooth autour */
void test_radio(void);

#endif /* TESTS_H_ */
