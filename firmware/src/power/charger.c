#include "charger.h"
#include "events.h"

#include <hal/nrf_power.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>

/* La sortie CHG peut hésiter au branchement : on attend qu'elle soit stable */
#define SETTLE_TIME K_MSEC(500) // le temps que CHG se stabilise après le branchement

/* Pendant la charge : délai entre deux vérifications que l'USB est toujours là */
#define USB_CHECK_PERIOD K_SECONDS(5) // vérification gratuite, et seulement pendant la charge

static const struct gpio_dt_spec chg = GPIO_DT_SPEC_GET(DT_PATH(zephyr_user), charging_gpios);

static struct gpio_callback chg_cb;
static struct k_work_delayable settle_work;
static bool reported;
static bool has_reported;

static void settle_handler(struct k_work *work)
{
	bool charging = charger_is_charging();

	if (!has_reported || charging != reported) {
		reported = charging;
		has_reported = true;
		events_post(EVT_CHARGE);
	}

	/* Pendant la charge, la présence de l'USB est revérifiée régulièrement */
	if (charging) {
		k_work_reschedule(&settle_work, USB_CHECK_PERIOD);
	}
}

/* Interruption : début ou fin de charge (ou rebond) */
static void on_chg_change(const struct device *port, struct gpio_callback *cb, uint32_t pins)
{
	k_work_reschedule(&settle_work, SETTLE_TIME);
}

int charger_init(void)
{
	int err;

	if (!gpio_is_ready_dt(&chg)) {
		return -ENODEV;
	}

	k_work_init_delayable(&settle_work, settle_handler);
	gpio_init_callback(&chg_cb, on_chg_change, BIT(chg.pin));

	err = gpio_pin_configure_dt(&chg, GPIO_INPUT);
	if (!err) {
		err = gpio_add_callback_dt(&chg, &chg_cb);
	}
	if (!err) {
		err = gpio_pin_interrupt_configure_dt(&chg, GPIO_INT_EDGE_BOTH);
	}

	k_work_reschedule(&settle_work, K_NO_WAIT);
	return err;
}

/* En charge : CHG à l'état bas et USB présent (VBUS) */
bool charger_is_charging(void)
{
	return nrf_power_usbregstatus_vbusdet_get(NRF_POWER) && gpio_pin_get_dt(&chg) == 1;
}
