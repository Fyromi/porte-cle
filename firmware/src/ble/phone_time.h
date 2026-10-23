/*
 * Heure de l'iPhone (interne au dossier ble/), via le service Bluetooth
 * standard "Current Time" qu'iOS fournit aux accessoires appairés : lue à
 * chaque connexion, puis reçue à chaque changement (heure d'été, réglage).
 */

#ifndef PHONE_TIME_H_
#define PHONE_TIME_H_

#include <stdint.h>

#include <zephyr/bluetooth/conn.h>

/* on_time reçoit l'heure locale de l'iPhone, en secondes depuis minuit */
int phone_time_init(void (*on_time)(int32_t sec_of_day));

/* Cherche le service et lit l'heure, une fois par connexion (recherche ANCS terminée) */
void phone_time_start(struct bt_conn *conn);

/* Déconnexion : la prochaine connexion relira l'heure */
void phone_time_stop(void);

#endif /* PHONE_TIME_H_ */
