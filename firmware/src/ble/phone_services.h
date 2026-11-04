/*
 * Recherche des services de l'iPhone (interne au dossier ble/).
 *
 * L'iPhone peut publier ANCS un peu après la connexion : on écoute aussi
 * son service GATT, qui prévient quand ses services changent. Une fois ANCS
 * trouvé (ou pas), on cherche le service heure (phone_time.c).
 */

#ifndef PHONE_SERVICES_H_
#define PHONE_SERVICES_H_

#include <zephyr/bluetooth/conn.h>

int phone_services_init(void);

/* Lance la recherche (liaison chiffrée établie) */
void phone_services_discover(struct bt_conn *conn);

#endif /* PHONE_SERVICES_H_ */
