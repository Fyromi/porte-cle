/*
 * Diagnostic de consommation (CONFIG_APP_POWER_REPORT) : ce qui empêche la
 * carte de dormir, résumé chaque minute en quelques lignes pour l'écran.
 */

#ifndef POWER_REPORT_H_
#define POWER_REPORT_H_

#include <stdbool.h>
#include <stddef.h>

/* Taille du texte du rapport (lignes séparées par '\n') */
#define POWER_REPORT_LEN 256

/* Lance les mesures */
void power_report_init(void);

/*
 * Écrit le rapport sur la dernière minute dans buf. false s'il est trop tôt
 * (moins d'une minute depuis le précédent) : rien à afficher de nouveau.
 */
bool power_report_take(char *buf, size_t size);

#endif /* POWER_REPORT_H_ */
