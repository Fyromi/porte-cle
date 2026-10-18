/* Connexion avec l'iPhone : annonce, connexion, appairage (suite : ancs_discovery.c) */

#include "ancs_link.h"
#include "ancs_discovery.h"
#include "ancs_notif.h"

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/hci.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/settings/settings.h>

LOG_MODULE_REGISTER(ancs_link, CONFIG_APP_LOG_LEVEL);

#define DEVICE_NAME     CONFIG_BT_DEVICE_NAME
#define DEVICE_NAME_LEN (sizeof(DEVICE_NAME) - 1)

/* L'annonce indique qu'on cherche le service ANCS de l'iPhone */
static const struct bt_data ad[] = {
	BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
	BT_DATA_BYTES(BT_DATA_SOLICIT128, BT_UUID_ANCS_VAL),
};

static const struct bt_data sd[] = {
	BT_DATA(BT_DATA_NAME_COMPLETE, DEVICE_NAME, DEVICE_NAME_LEN),
};

static void advertise(void)
{
	int err = bt_le_adv_start(BT_LE_ADV_CONN_FAST_1, ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));

	if (err) {
		LOG_ERR("Annonce impossible (err %d)", err);
		return;
	}

	LOG_INF("Annonce (nom : %s)", DEVICE_NAME);
}

static void connected(struct bt_conn *conn, uint8_t err)
{
	if (err) {
		LOG_WRN("Connexion échouée (0x%02x)", err);
		return;
	}

	LOG_INF("iPhone connecté");

	/* ANCS exige une liaison chiffrée : déclenche l'appairage */
	err = bt_conn_set_security(conn, BT_SECURITY_L2);
	if (err) {
		LOG_ERR("Sécurité impossible (err %d)", err);
	}
}

static void disconnected(struct bt_conn *conn, uint8_t reason)
{
	LOG_INF("iPhone déconnecté (0x%02x)", reason);
	ancs_notif_stop();
}

static void security_changed(struct bt_conn *conn, bt_security_t level,
			     enum bt_security_err err)
{
	if (err) {
		LOG_WRN("Échec de la sécurité (err %d)", err);
		return;
	}

	if (level >= BT_SECURITY_L2) {
		ancs_discovery_start(conn);
	}
}

/* L'objet connexion est libéré : on peut se ré-annoncer */
static void recycled(void)
{
	advertise();
}

BT_CONN_CB_DEFINE(conn_callbacks) = {
	.connected = connected,
	.disconnected = disconnected,
	.security_changed = security_changed,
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

/* Services lus sur l'iPhone : notifications (ANCS) */
static int clients_init(const struct ancs_link_cb *cb)
{
	int err = ancs_notif_init(cb);

	if (!err) {
		err = ancs_discovery_init();
	}

	return err;
}

int ancs_link_init(const struct ancs_link_cb *cb)
{
	int err;

	err = clients_init(cb);
	if (!err) {
		err = bt_start();
	}
	if (!err) {
		err = bt_conn_auth_info_cb_register(&auth_info_cb);
	}
	if (!err) {
		advertise();
	}

	return err;
}
