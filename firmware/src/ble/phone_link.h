/*
 * Lien Bluetooth avec l'iPhone : tout ce que l'application voit du dossier ble/.
 *
 * Le porte-clé s'annonce (advertising.c) ; une fois connecté et appairé, il
 * cherche les services de l'iPhone (phone_services.c) :
 *   - ANCS (Apple Notification Center Service) : l'iPhone signale chaque
 *     notification, on en lit le texte (ancs_notif.c) et on le transmet à
 *     l'application, qui dit si elle était pour elle ;
 *   - Current Time : l'heure de l'iPhone (phone_time.c).
 * Le niveau de batterie est publié par le service Bluetooth Batterie
 * (power/battery.c), que l'iPhone lit de lui-même.
 */

#ifndef PHONE_LINK_H_
#define PHONE_LINK_H_

#include <stdbool.h>
#include <stdint.h>

struct phone_link_cb {
	/*
	 * Texte d'une notification (appelé depuis le thread Bluetooth). Renvoie
	 * true si elle était pour l'application : elle est alors effacée de
	 * l'iPhone, pour ne pas remplir son centre de notifications.
	 */
	bool (*message)(const char *msg);
	/* L'iPhone est connecté et les notifications sont activées (ou plus) */
	void (*ready)(bool ready);
	/* Heure locale de l'iPhone, en secondes depuis minuit (thread Bluetooth) */
	void (*time)(int32_t sec_of_day);
};

int phone_link_init(const struct phone_link_cb *cb);

/*
 * Oublie l'iPhone appairé (pour en appairer un autre, ou repartir de zéro) :
 * coupe la connexion et efface les clés. L'annonce reprend d'elle-même.
 */
int phone_link_forget(void);

#endif /* PHONE_LINK_H_ */
