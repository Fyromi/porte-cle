/*
 * État du chargeur de batterie (BQ25101 de la XIAO), lu sur sa sortie CHG
 * (charging-gpios dans zephyr,user de l'overlay) et sur la présence de
 * l'USB. Chaque début ou fin de charge envoie EVT_CHARGE (voir events.h).
 */

#ifndef POWER_CHARGER_H_
#define POWER_CHARGER_H_

#include <stdbool.h>

/* Surveille la sortie CHG et envoie un premier EVT_CHARGE avec l'état actuel */
int charger_init(void);

/* Batterie en cours de recharge ? */
bool charger_is_charging(void);

#endif /* POWER_CHARGER_H_ */
