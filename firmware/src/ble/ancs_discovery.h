/*
 * Recherche des services de l'iPhone (interne au dossier ble/).
 *
 * L'iPhone peut publier ANCS un peu après la connexion : on écoute aussi
 * son service GATT, qui prévient quand ses services changent. Une fois ANCS
 * trouvé (ou pas), on cherche le service heure (phone_time.c).
 */

#ifndef ANCS_DISCOVERY_H_
#define ANCS_DISCOVERY_H_

#include <zephyr/bluetooth/conn.h>

int ancs_discovery_init(void);

/* Lance la recherche (liaison chiffrée établie) */
void ancs_discovery_start(struct bt_conn *conn);

#endif /* ANCS_DISCOVERY_H_ */
