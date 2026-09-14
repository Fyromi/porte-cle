#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#define PERIODE_MS 500

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_NODELABEL(led_test), gpios);

int main(void)
{
	if (!gpio_is_ready_dt(&led)) {
		return 0;
	}

	gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);

	while (1) {
		gpio_pin_toggle_dt(&led);
		k_msleep(PERIODE_MS);
	}
}
