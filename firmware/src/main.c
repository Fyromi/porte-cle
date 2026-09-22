/*
 * Premier essai de l'écran e-ink : un texte en dur, rien d'autre.
 */

#include <zephyr/device.h>
#include <zephyr/display/cfb.h>
#include <zephyr/drivers/display.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(app, LOG_LEVEL_INF);

static const struct device *const display = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));

int main(void)
{
	int err;

	if (!device_is_ready(display)) {
		LOG_ERR("Écran pas prêt");
		return 0;
	}

	if (display_set_pixel_format(display, PIXEL_FORMAT_MONO10) != 0) {
		LOG_ERR("Format de pixel refusé");
		return 0;
	}

	err = cfb_framebuffer_init(display);
	if (err) {
		LOG_ERR("CFB : err %d", err);
		return 0;
	}

	cfb_framebuffer_clear(display, true);
	cfb_print(display, "Bonjour", 0, 0);
	cfb_print(display, "porte-cle", 0, 20);

	err = cfb_framebuffer_finalize(display);
	LOG_INF("Écran mis à jour (err %d)", err);

	return 0;
}
