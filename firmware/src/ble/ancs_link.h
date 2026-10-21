/*
 * Lien Bluetooth avec l'iPhone : tout ce que l'application voit du dossier ble/.
 *
 * Le porte-clé s'annonce (ancs_adv.c) ; une fois connecté et appairé, il
 * cherche le service ANCS (Apple Notification Center Service) de l'iPhone
 * (ancs_discovery.c). L'iPhone signale alors chaque notification, on en lit
 * le texte (ancs_notif.c) et on le transmet à l'application s'il commence
 * par TRANSIT_PREFIX.
 */

#ifndef ANCS_LINK_H_
#define ANCS_LINK_H_

#include <stdbool.h>
#include <stdint.h>

struct ancs_link_cb {
	/* Texte d'une notification de notre serveur (appelé depuis le thread Bluetooth) */
	void (*message)(const char *msg);
	/* L'iPhone est connecté et les notifications sont activées (ou plus) */
	void (*ready)(bool ready);
};

int ancs_link_init(const struct ancs_link_cb *cb);

#endif /* ANCS_LINK_H_ */
