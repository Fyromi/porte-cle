/*
 * Notifications de l'iPhone en attente de lecture (interne au dossier ble/) :
 * une file, lue dans l'ordre d'arrivée. Pleine, elle refuse les nouvelles.
 *
 * Pas de verrou ici : appelé uniquement sous celui de ancs_cmd.c.
 */

#ifndef ANCS_QUEUE_H_
#define ANCS_QUEUE_H_

#include <stdbool.h>

#include "ancs_client.h"

#define ANCS_QUEUE_SIZE 8

void ancs_queue_clear(void);

/* Ajoute la notification (ignorée si elle est déjà en attente ou si la file est pleine) */
void ancs_queue_push(const struct bt_ancs_evt_notif *notif);

/* Retire la plus ancienne. Renvoie false si la file est vide. */
bool ancs_queue_pop(struct bt_ancs_evt_notif *notif);

#endif /* ANCS_QUEUE_H_ */
