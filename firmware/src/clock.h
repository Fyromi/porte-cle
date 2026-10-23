/*
 * Horloge locale : heure du jour, réglée sur l'heure de l'iPhone à chaque
 * connexion, et recalée sur l'heure d'envoi de chaque message du serveur.
 * Entre les deux, elle avance toute seule (quartz, quelques secondes de
 * dérive par jour au pire).
 * À utiliser depuis un seul thread (main).
 */

#ifndef CLOCK_H_
#define CLOCK_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define CLOCK_SEC_PER_DAY (24 * 3600)

/*
 * Recale l'horloge sur l'heure d'un message du serveur (secondes depuis
 * minuit). Un message en retard de plus d'une minute (notification restée
 * sur l'iPhone pendant une absence) ne fait pas reculer l'horloge.
 */
void clock_sync(int32_t sec_of_day);

/* Heure exacte de l'iPhone (secondes depuis minuit) : toujours prise */
void clock_set_exact(int32_t sec_of_day);

/* Secondes depuis minuit */
int32_t clock_now(void);

/* "HH:MM" */
void clock_format(char *buf, size_t size);

/* HHMM (ex. 1230) -> minutes depuis minuit */
int32_t clock_hhmm_to_minutes(uint16_t hhmm);

/* L'heure actuelle est-elle dans [start, end[ (HHMM, minuit possible au milieu) ? */
bool clock_in_window(uint16_t start_hhmm, uint16_t end_hhmm);

/* Millisecondes avant le prochain changement de minute */
int32_t clock_ms_to_next_minute(void);

#endif /* CLOCK_H_ */
