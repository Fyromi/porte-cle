/* Connexion avec l'iPhone : connexion, appairage (suite : phone_services.c) */

#include "phone_link.h"
#include "advertising.h"
#include "phone_services.h"
#include "ancs_notif.h"
#include "phone_time.h"

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/hci.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/settings/settings.h>

LOG_MODULE_REGISTER(phone_link, CONFIG_APP_LOG_LEVEL);

/* Attente entre le chiffrement de la liaison et la recherche des services de l'iPhone */
#define DISCOVERY_DELAY K_SECONDS(10) // je crois que l'iPhone a fini de s'installer au bout de 10 s

static struct k_work_delayable discovery_work;
static atomic_ptr_t discovery_conn; /* connexion en attente de la recherche */

/* Abandonne la recherche prévue, s'il y en a une */
static void discovery_cancel(void)
{
	struct bt_conn *conn;

	k_work_cancel_delayable(&discovery_work);
	conn = atomic_ptr_clear(&discovery_conn);

	if (conn) {
		bt_conn_unref(conn);
	}
}

static void discovery_handler(struct k_work *work)
{
	struct bt_conn *conn = atomic_ptr_clear(&discovery_conn);

	if (conn) {
		phone_services_discover(conn);
		bt_conn_unref(conn);
	}
}

static void discovery_schedule(struct bt_conn *conn)
{
	struct bt_conn *old = atomic_ptr_set(&discovery_conn, bt_conn_ref(conn));

	if (old) {
		bt_conn_unref(old);
	}

	k_work_reschedule(&discovery_work, DISCOVERY_DELAY);
}

static void connected(struct bt_conn *conn, uint8_t err)
{
	if (err) {
		LOG_WRN("Connexion échouée (0x%02x)", err);
		return;
	}

	LOG_INF("iPhone connecté");
	advertising_connected();

	/* ANCS exige une liaison chiffrée : déclenche l'appairage */
	err = bt_conn_set_security(conn, BT_SECURITY_L2);
	if (err) {
		LOG_ERR("Sécurité impossible (err %d)", err);
	}
}

static void disconnected(struct bt_conn *conn, uint8_t reason)
{
	LOG_INF("iPhone déconnecté (0x%02x)", reason);
	discovery_cancel();
	ancs_notif_stop();
	phone_time_stop();
	advertising_start();
}

static void security_changed(struct bt_conn *conn, bt_security_t level,
			     enum bt_security_err err)
{
	if (err) {
		LOG_WRN("Échec de la sécurité (err %d)", err);
		return;
	}

	if (level >= BT_SECURITY_L2) {
		discovery_schedule(conn);
	}
}

/* Réglages de liaison acceptés par l'iPhone (voir prj.conf) */
static void le_param_updated(struct bt_conn *conn, uint16_t interval, uint16_t latency,
			     uint16_t timeout)
{
	LOG_INF("Liaison : rendez-vous %u ms, latence %u, coupure %u ms",
		interval * 5 / 4, latency, timeout * 10);
}

/* L'objet connexion est libéré : on peut se ré-annoncer */
static void recycled(void)
{
	advertising_resume();
}

BT_CONN_CB_DEFINE(conn_callbacks) = {
	.connected = connected,
	.disconnected = disconnected,
	.security_changed = security_changed,
	.le_param_updated = le_param_updated,
	.recycled = recycled,
};

static void pairing_complete(struct bt_conn *conn, bool bonded)
{
	LOG_INF("Appairage réussi (mémorisé : %d)", bonded);
}

static void pairing_failed(struct bt_conn *conn, enum bt_security_err reason)
{
	LOG_WRN("Appairage échoué (raison %d)", reason);
	bt_conn_disconnect(conn, BT_HCI_ERR_REMOTE_USER_TERM_CONN);
}

static struct bt_conn_auth_info_cb auth_info_cb = {
	.pairing_complete = pairing_complete,
	.pairing_failed = pairing_failed,
};

/* Allume le Bluetooth et recharge l'appairage mémorisé */
static int bt_start(void)
{
	int err = bt_enable(NULL);

	if (!err && IS_ENABLED(CONFIG_SETTINGS)) {
		err = settings_load();
	}

	return err;
}

/* Services lus sur l'iPhone : notifications (ANCS) et heure */
static int clients_init(const struct phone_link_cb *cb)
{
	int err = ancs_notif_init(cb);

	if (!err) {
		err = phone_services_init();
	}
	if (!err) {
		err = phone_time_init(cb->time);
	}

	return err;
}

int phone_link_forget(void)
{
	int err = bt_unpair(BT_ID_DEFAULT, BT_ADDR_LE_ANY);

	if (err) {
		LOG_ERR("Effacement de l'appairage impossible (err %d)", err);
	} else {
		LOG_INF("Appairage effacé : iPhone oublié");
	}

	return err;
}

int phone_link_init(const struct phone_link_cb *cb)
{
	int err;

	advertising_init();
	k_work_init_delayable(&discovery_work, discovery_handler);

	err = clients_init(cb);
	if (!err) {
		err = bt_start();
	}
	if (!err) {
		err = bt_conn_auth_info_cb_register(&auth_info_cb);
	}
	if (!err) {
		advertising_start();
	}

	return err;
}
