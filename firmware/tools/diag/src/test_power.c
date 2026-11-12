/*
 * Alimentation : sortie du régulateur 3,3 V, tension de la batterie (pont
 * diviseur de la XIAO), et cohérence du chargeur avec l'USB branché.
 */

#include "report.h"
#include "tests.h"

#include <hal/nrf_power.h>
#include <zephyr/device.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(power, LOG_LEVEL_INF);

/* Batterie assez vide pour que le chargeur doive charger (mV) */
#define SHOULD_CHARGE_MV 4000

static const struct device *const vbatt = DEVICE_DT_GET(DT_NODELABEL(vbatt));
static const struct adc_dt_spec vdd = ADC_DT_SPEC_GET(DT_PATH(zephyr_user));
static const struct gpio_dt_spec charging =
	GPIO_DT_SPEC_GET(DT_PATH(zephyr_user), charging_gpios);

static int vdd_mv(void)
{
	int16_t sample;
	int32_t mv;
	struct adc_sequence seq = {.buffer = &sample, .buffer_size = sizeof(sample)};

	if (!adc_is_ready_dt(&vdd) || adc_channel_setup_dt(&vdd) != 0 ||
	    adc_sequence_init_dt(&vdd, &seq) != 0 || adc_read_dt(&vdd, &seq) != 0) {
		return -1;
	}

	mv = sample;
	return adc_raw_to_millivolts_dt(&vdd, &mv) == 0 ? mv : -1;
}

static int battery_mv(void)
{
	struct sensor_value volts;

	if (!device_is_ready(vbatt) || sensor_sample_fetch(vbatt) != 0 ||
	    sensor_channel_get(vbatt, SENSOR_CHAN_VOLTAGE, &volts) != 0) {
		return -1;
	}

	return volts.val1 * 1000 + volts.val2 / 1000;
}

static void test_charger(int bat_mv)
{
	bool usb = nrf_power_usbregstatus_vbusdet_get(NRF_POWER);
	bool charge = gpio_is_ready_dt(&charging) &&
		      gpio_pin_configure_dt(&charging, GPIO_INPUT) == 0 &&
		      gpio_pin_get_dt(&charging) == 1;

	LOG_INF("USB %s, chargeur %s (LED rouge %s)", usb ? "branche" : "absent",
		charge ? "en charge" : "au repos", charge ? "allumee" : "eteinte");

	if (usb && bat_mv > 0 && bat_mv < SHOULD_CHARGE_MV) {
		report("Chargeur", charge, charge ? "charge la batterie" :
		       "USB branche, batterie pas pleine, mais pas de charge");
	} else if (!usb) {
		report("Chargeur", !charge, charge ? "dit charger sans USB : sortie CHG ?" :
		       "au repos (pas d'USB)");
	}
}

void test_power(void)
{
	int vdd = vdd_mv();
	int bat = battery_mv();

	report("Alimentation 3,3 V", vdd >= 3150 && vdd <= 3450,
	       "%d mV (attendu 3200 a 3400)", vdd);

	if (bat < 2000) {
		report("Batterie", false, "%d mV : pas de batterie vue (fil, soudure, "
		       "ou inversee ?)", bat);
	} else {
		report("Batterie", bat >= 3000 && bat <= 4300,
		       "%d mV (LiPo : 3000 a 4250 ; sans batterie sur USB, ~4200 aussi)", bat);
	}

	test_charger(bat);
}
