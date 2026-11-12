/*
 * Radio : écoute 5 s les appareils Bluetooth autour (téléphones, montres...).
 * En entendre = radio et antenne en état. Le plus proche donne une idée de
 * la sensibilité : un téléphone posé à côté s'entend vers -40 à -60 dBm.
 */

#include "report.h"
#include "tests.h"

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(radio, LOG_LEVEL_INF);

#define LISTEN_TIME K_SECONDS(5)
#define MAX_DEVICES 32

static bt_addr_le_t heard[MAX_DEVICES];
static int heard_count;
static int8_t best_rssi;

static void on_device(const bt_addr_le_t *addr, int8_t rssi, uint8_t type,
		      struct net_buf_simple *ad)
{
	if (rssi > best_rssi) {
		best_rssi = rssi;
	}

	for (int i = 0; i < heard_count; i++) {
		if (bt_addr_le_eq(&heard[i], addr)) {
			return;
		}
	}

	if (heard_count < MAX_DEVICES) {
		bt_addr_le_copy(&heard[heard_count++], addr);
	}
}

void test_radio(void)
{
	int err = bt_enable(NULL);

	if (err) {
		report("Bluetooth", false, "demarrage impossible (err %d)", err);
		return;
	}

	heard_count = 0;
	best_rssi = -127;
	err = bt_le_scan_start(BT_LE_SCAN_PASSIVE, on_device);
	if (err) {
		report("Bluetooth", false, "ecoute impossible (err %d)", err);
		return;
	}

	k_sleep(LISTEN_TIME);
	bt_le_scan_stop();

	report("Radio Bluetooth", heard_count > 0,
	       "%d appareils entendus en 5 s, le plus proche a %d dBm", heard_count, best_rssi);
}
