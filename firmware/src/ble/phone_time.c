#include "phone_time.h"

#include <zephyr/logging/log.h>

#include <bluetooth/gatt_dm.h>
#include <bluetooth/services/cts_client.h>

LOG_MODULE_REGISTER(phone_time, CONFIG_APP_LOG_LEVEL);

static struct bt_cts_client cts_c;
static void (*time_cb)(int32_t sec_of_day);
static atomic_t started;

static void publish(const struct bt_cts_current_time *current)
{
	const struct bt_cts_exact_time_256 *t = &current->exact_time_256;

	LOG_INF("Heure de l'iPhone : %02u:%02u:%02u", t->hours, t->minutes, t->seconds);
	if (time_cb) {
		time_cb((t->hours * 60 + t->minutes) * 60 + t->seconds);
	}
}

static void on_read(struct bt_cts_client *client, struct bt_cts_current_time *current, int err)
{
	if (err) {
		LOG_WRN("Lecture de l'heure de l'iPhone impossible (err %d)", err);
		return;
	}

	publish(current);
}

static void on_notify(struct bt_cts_client *client, struct bt_cts_current_time *current)
{
	publish(current);
}

static void found(struct bt_gatt_dm *dm, void *ctx)
{
	int err = bt_cts_handles_assign(dm, &cts_c);

	if (!err) {
		err = bt_cts_read_current_time(&cts_c, on_read);
	}
	if (!err) {
		err = bt_cts_subscribe_current_time(&cts_c, on_notify);
	}
	if (err) {
		LOG_WRN("Service heure de l'iPhone inutilisable (err %d)", err);
	}

	bt_gatt_dm_data_release(dm);
}

static void not_found(struct bt_conn *conn, void *ctx)
{
	LOG_WRN("Service heure introuvable sur l'iPhone");
}

static void error_found(struct bt_conn *conn, int err, void *ctx)
{
	LOG_WRN("Recherche du service heure échouée (err %d)", err);
}

static const struct bt_gatt_dm_cb dm_cb = {
	.completed = found,
	.service_not_found = not_found,
	.error_found = error_found,
};

int phone_time_init(void (*on_time)(int32_t sec_of_day))
{
	time_cb = on_time;
	return bt_cts_client_init(&cts_c);
}

void phone_time_start(struct bt_conn *conn)
{
	/* Une recherche à la fois : si une autre tourne, on réessaiera à sa fin */
	if (!atomic_get(&started) && bt_gatt_dm_start(conn, BT_UUID_CTS, &dm_cb, NULL) == 0) {
		atomic_set(&started, 1);
	}
}

void phone_time_stop(void)
{
	atomic_set(&started, 0);
}
