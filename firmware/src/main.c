#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#define DUREE_VERT_MS   10000
#define DUREE_ORANGE_MS 3000
#define DUREE_ROUGE_MS  10000

static const struct gpio_dt_spec rouge  = GPIO_DT_SPEC_GET(DT_NODELABEL(feu_rouge),  gpios);
static const struct gpio_dt_spec orange = GPIO_DT_SPEC_GET(DT_NODELABEL(feu_orange), gpios);
static const struct gpio_dt_spec vert   = GPIO_DT_SPEC_GET(DT_NODELABEL(feu_vert),   gpios);
static const struct gpio_dt_spec boutton_vert = GPIO_DT_SPEC_GET(DT_NODELABEL(boutton_vert), gpios);

int main(void)
{
	gpio_pin_configure_dt(&rouge, GPIO_OUTPUT);
	gpio_pin_configure_dt(&orange, GPIO_OUTPUT);
	gpio_pin_configure_dt(&vert, GPIO_OUTPUT);
	gpio_pin_configure_dt(&boutton_vert, GPIO_INPUT);

	while (1) {

		if (gpio_pin_get_dt(&boutton_vert))
		{
			gpio_pin_set_dt(&vert, 1);
			k_msleep(DUREE_VERT_MS);
			gpio_pin_set_dt(&vert, 0);
		}
		

		gpio_pin_set_dt(&vert, 1);
		k_msleep(DUREE_VERT_MS);
		gpio_pin_set_dt(&vert, 0);

		gpio_pin_set_dt(&orange, 1);
		k_msleep(DUREE_ORANGE_MS);
		gpio_pin_set_dt(&orange, 0);

		gpio_pin_set_dt(&rouge, 1);
		k_msleep(DUREE_ROUGE_MS);
		gpio_pin_set_dt(&rouge, 0);
	}
}
