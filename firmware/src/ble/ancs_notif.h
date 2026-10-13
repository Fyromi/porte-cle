/*
 * Notifications de l'iPhone (interne au dossier ble/).
 *
 * Pour chaque notification signalée par l'iPhone, on demande son texte et
 * on le transmet à l'application.
 */

#ifndef ANCS_NOTIF_H_
#define ANCS_NOTIF_H_

#include <bluetooth/services/ancs_client.h>

#include "ancs_link.h"

int ancs_notif_init(const struct ancs_link_cb *cb);

/* Client ANCS, à relier au service trouvé sur l'iPhone */
struct bt_ancs_client *ancs_notif_client(void);

/* Service ANCS trouvé : abonnement aux notifications */
int ancs_notif_start(void);

/* iPhone déconnecté */
void ancs_notif_stop(void);

#endif /* ANCS_NOTIF_H_ */
