/*
 * Commandes envoyées à l'iPhone (interne au dossier ble/).
 *
 * Le client ANCS ne traite qu'une commande à la fois, et le texte d'une
 * notification arrive en plusieurs morceaux. Ce module envoie donc les
 * commandes une par une : l'effacement en attente d'abord, puis les
 * lectures, la notification la plus récente en premier (ancs_queue.c).
 */

#ifndef ANCS_CMD_H_
#define ANCS_CMD_H_

#include <stdbool.h>
#include <stdint.h>

#include "ancs_client.h"

void ancs_cmd_init(struct bt_ancs_client *client);

/* Autorise (iPhone prêt) ou stoppe et vide la file (déconnexion) */
void ancs_cmd_enable(bool enable);

/* Demande le texte de la notification (les plus récentes sont lues d'abord) */
void ancs_cmd_read(const struct bt_ancs_evt_notif *notif);

/*
 * Efface la notification de l'iPhone. Reporté si elle a été remplacée (même
 * id Bark) pendant sa lecture : elle attend alors d'être relue, et c'est
 * cette nouvelle lecture qui l'effacera.
 */
void ancs_cmd_dismiss(uint32_t uid);

/* Réponse complète reçue (texte de la notification) : commande suivante */
void ancs_cmd_done(void);

#endif /* ANCS_CMD_H_ */
