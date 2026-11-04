/*
 * Repris de l'exemple nRF Connect SDK samples/bluetooth/peripheral_ancs_client.
 */

#include "phone_services.h"
#include "ancs_notif.h"
#include "phone_time.h"

#include <zephyr/logging/log.h>

#include <bluetooth/gatt_dm.h>
#include <bluetooth/services/gattp.h>

LOG_MODULE_REGISTER(phone_services, CONFIG_APP_LOG_LEVEL);

enum {
	DISCOVERY_ONGOING,
	DISCOVERY_SUCCEEDED,
	SERVICE_CHANGED_INDICATED,
};

static atomic_t flags;
static struct bt_gattp gattp;

static void discover_ancs(struct bt_conn *conn, bool retry);

static void discovery_finished(struct bt_conn *conn)
{
	atomic_clear_bit(&flags, DISCOVERY_ONGOING);
	discover_ancs(conn, true);

	/* Une seule recherche de service à la fois : l'heure passe après ANCS */
	phone_time_start(conn);
}

static void ancs_found(struct bt_gatt_dm *dm, void *ctx)
{
	struct bt_conn *conn = bt_gatt_dm_conn_get(dm);
	int err = bt_ancs_handles_assign(dm, ancs_notif_client());

	if (!err) {
		err = ancs_notif_start();
	}

	if (err) {
		LOG_ERR("Service ANCS inutilisable (err %d)", err);
	} else {
		atomic_set_bit(&flags, DISCOVERY_SUCCEEDED);
	}

	bt_gatt_dm_data_release(dm);
	discovery_finished(conn);
}

static void ancs_not_found(struct bt_conn *conn, void *ctx)
{
	LOG_WRN("Service ANCS introuvable");
	discovery_finished(conn);
}

static void ancs_error(struct bt_conn *conn, int err, void *ctx)
{
	LOG_WRN("Recherche ANCS échouée (err %d)", err);
	discovery_finished(conn);
}

static const struct bt_gatt_dm_cb ancs_cb = {
	.completed = ancs_found,
	.service_not_found = ancs_not_found,
	.error_found = ancs_error,
};

/* Une recherche est-elle utile ? (relance seulement après un "Service Changed") */
static bool discovery_needed(bool retry)
{
	if (atomic_test_bit(&flags, DISCOVERY_SUCCEEDED)) {
		return false;
	}

	return !retry || atomic_test_and_clear_bit(&flags, SERVICE_CHANGED_INDICATED);
}

static void discover_ancs(struct bt_conn *conn, bool retry)
{
	/* Une seule recherche à la fois */
	if (atomic_test_and_set_bit(&flags, DISCOVERY_ONGOING)) {
		return;
	}

	if (!discovery_needed(retry) || bt_gatt_dm_start(conn, BT_UUID_ANCS, &ancs_cb, NULL)) {
		atomic_clear_bit(&flags, DISCOVERY_ONGOING);
	}
}

static void service_changed(struct bt_gattp *client,
			    const struct bt_gattp_handle_range *handle_range, int err)
{
	if (!err) {
		atomic_set_bit(&flags, SERVICE_CHANGED_INDICATED);
		discover_ancs(client->conn, true);
	}
}

static void gattp_found(struct bt_gatt_dm *dm, void *ctx)
{
	struct bt_conn *conn = bt_gatt_dm_conn_get(dm);

	if (bt_gatt_dm_attr_cnt(dm) > 1 && bt_gattp_handles_assign(dm, &gattp) == 0) {
		bt_gattp_subscribe_service_changed(&gattp, service_changed);
	}

	bt_gatt_dm_data_release(dm);
	discover_ancs(conn, false);
}

static void gattp_not_found(struct bt_conn *conn, void *ctx)
{
	discover_ancs(conn, false);
}

static void gattp_error(struct bt_conn *conn, int err, void *ctx)
{
	discover_ancs(conn, false);
}

static const struct bt_gatt_dm_cb gattp_cb = {
	.completed = gattp_found,
	.service_not_found = gattp_not_found,
	.error_found = gattp_error,
};

int phone_services_init(void)
{
	return bt_gattp_init(&gattp);
}

void phone_services_discover(struct bt_conn *conn)
{
	atomic_clear(&flags);

	if (bt_gatt_dm_start(conn, BT_UUID_GATT, &gattp_cb, NULL)) {
		discover_ancs(conn, false);
	}
}
