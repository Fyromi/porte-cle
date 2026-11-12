/*
 * La carte elle-même : température de la puce (une puce qui chauffe trahit
 * un court-circuit) et flash externe de la XIAO (lecture de son identifiant).
 */

#include "report.h"
#include "tests.h"

#include <string.h>

#include <zephyr/device.h>
#include <zephyr/drivers/flash.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(board, LOG_LEVEL_INF);

#define FLASH_NODE DT_NODELABEL(p25q16h)

static const struct device *const die_temp = DEVICE_DT_GET(DT_NODELABEL(temp));
static const struct device *const ext_flash = DEVICE_DT_GET(FLASH_NODE);
static const uint8_t expected_id[] = DT_PROP(FLASH_NODE, jedec_id);

static void test_temperature(void)
{
	struct sensor_value temp;

	if (!device_is_ready(die_temp) || sensor_sample_fetch(die_temp) != 0 ||
	    sensor_channel_get(die_temp, SENSOR_CHAN_DIE_TEMP, &temp) != 0) {
		report("Puce (temperature)", false, "capteur illisible");
		return;
	}

	report("Puce (temperature)", temp.val1 >= 5 && temp.val1 <= 50,
	       "%d C (piece : 15 a 35 ; plus chaud = quelque chose chauffe)", temp.val1);
}

static void test_flash(void)
{
	uint8_t id[sizeof(expected_id)];

	if (!device_is_ready(ext_flash) || flash_read_jedec_id(ext_flash, id) != 0) {
		report("Flash externe", false, "ne repond pas");
		return;
	}

	report("Flash externe", memcmp(id, expected_id, sizeof(id)) == 0,
	       "identifiant %02x %02x %02x (attendu %02x %02x %02x)", id[0], id[1], id[2],
	       expected_id[0], expected_id[1], expected_id[2]);
}

void test_board(void)
{
	test_temperature();
	test_flash();
}
