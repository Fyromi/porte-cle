/*
 * Niveau de la batterie LiPo : tension mesurée à travers le pont diviseur
 * de la XIAO (nœud vbatt de l'overlay), convertie en pourcentage, et publiée
 * en Bluetooth (service Batterie : widget Batteries de l'iPhone).
 * À utiliser depuis un seul thread (main).
 */

#ifndef POWER_BATTERY_H_
#define POWER_BATTERY_H_

#include <stdbool.h>
#include <stdint.h>

/* Valeur de battery_percent() si la mesure est impossible */
#define BATTERY_UNKNOWN (-1)

/*
 * Pourcentage 0-100. Mesuré au démarrage, à la fin de la nuit et à midi
 * (l'autonomie se compte en mois ; peu de mesures = jauge stable, sans
 * yoyo dû aux pics de courant de l'écran et de la radio). Entre deux
 * mesures, renvoie la dernière valeur.
 */
int8_t battery_percent(void);

/* Tension de la batterie en mV, mesurée maintenant (diagnostic) ; négatif si impossible */
int battery_read_mv(void);

/* À appeler à chaque changement : pas de mesure pendant la charge, une à la fin */
void battery_set_charging(bool charging);

#endif /* POWER_BATTERY_H_ */
