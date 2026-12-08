/*
 * Notifications de l'iPhone en attente de lecture (interne au dossier ble/).
 *
 * À la reconnexion, l'iPhone annonce d'un coup toutes les notifications de
 * son Centre de notifications (horaires arrivés pendant l'absence, autres
 * apps). On les range dans une pile : la plus récente est lue en premier.
 * Pleine, la pile oublie la plus ancienne.
 *
 * Pas de verrou ici : appelé uniquement sous celui de ancs_cmd.c.
 */

#ifndef ANCS_QUEUE_H_
#define ANCS_QUEUE_H_

#include <stdbool.h>

#include "ancs_client.h"

/* Une notification en attente par panneau (25 au plus), plus celles des autres apps */
#define ANCS_QUEUE_SIZE 48 // 25 panneaux, et de la marge pour les autres apps

void ancs_queue_clear(void);

/* Ajoute la notification (ignorée si elle est déjà en attente) */
void ancs_queue_push(const struct bt_ancs_evt_notif *notif);

/* Retire la plus récente. Renvoie false si la pile est vide. */
bool ancs_queue_pop(struct bt_ancs_evt_notif *notif);

/* Cette notification attend-elle d'être lue ? */
bool ancs_queue_contains(uint32_t uid);

#endif /* ANCS_QUEUE_H_ */
