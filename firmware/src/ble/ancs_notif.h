/*
 * Notifications de l'iPhone (interne au dossier ble/).
 *
 * Pour chaque notification signalée par l'iPhone, on demande son texte et
 * on le transmet à l'application ; si elle dit qu'il était pour elle, on
 * efface la notification de l'iPhone.
 */

#ifndef ANCS_NOTIF_H_
#define ANCS_NOTIF_H_

#include "ancs_client.h"
#include "phone_link.h"

int ancs_notif_init(const struct phone_link_cb *cb);

/* Client ANCS, à relier au service trouvé sur l'iPhone */
struct bt_ancs_client *ancs_notif_client(void);

/* Service ANCS trouvé : abonnement aux notifications */
int ancs_notif_start(void);

/* iPhone déconnecté */
void ancs_notif_stop(void);

#endif /* ANCS_NOTIF_H_ */
