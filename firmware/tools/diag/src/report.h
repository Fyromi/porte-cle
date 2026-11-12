/*
 * Résultats des tests : une ligne [ OK ] ou [ECHEC] dans les logs par test,
 * et la liste des tests ratés pour l'écran de fin.
 */

#ifndef REPORT_H_
#define REPORT_H_

#include <stdbool.h>

/* name : court et sans accent (il peut s'afficher sur l'écran) */
void report(const char *name, bool ok, const char *fmt, ...);

int report_total(void);
int report_failures(void);

/* Nom du i-ème test raté */
const char *report_failure(int i);

#endif /* REPORT_H_ */
