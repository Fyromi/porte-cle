/*
 * Essai de l'écran e-ink : texte en dur, en deux tailles de police.
 */

#include <zephyr/device.h>
#include <zephyr/display/cfb.h>
#include <zephyr/drivers/display.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(app, LOG_LEVEL_INF);

static const struct device *const display = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));

/* Index de la police de cette hauteur, ou -1 */
static int find_font(uint8_t height)
{
	int count = cfb_get_numof_fonts(display);

	for (int i = 0; i < count; i++) {
		uint8_t w;
		uint8_t h;

		if (cfb_get_font_size(display, i, &w, &h) == 0 && h == height) {
			return i;
		}
	}

	return -1;
}

static void print(int font, const char *text, int x, int y)
{
	if (font >= 0) {
		cfb_framebuffer_set_font(display, font);
	}
	cfb_print(display, text, x, y);
}

int main(void)
{
	int small;
	int big;

	if (!device_is_ready(display)) {
		LOG_ERR("Écran pas prêt");
		return 0;
	}

	/* Selon le driver, le noir est 0 ou 1 */
	if (display_set_pixel_format(display, PIXEL_FORMAT_MONO10) != 0 &&
	    display_set_pixel_format(display, PIXEL_FORMAT_MONO01) != 0) {
		LOG_ERR("Format de pixel refusé");
		return 0;
	}

	if (cfb_framebuffer_init(display)) {
		LOG_ERR("CFB indisponible");
		return 0;
	}

	small = find_font(16);
	big = find_font(32);
	LOG_INF("Polices : petite %d, grande %d", small, big);

	cfb_framebuffer_clear(display, false);
	print(big, "4 min", 20, 30);
	print(small, "Chateau de Vincennes", 4, 4);
	print(small, "Nation", 4, 104);

	/* Rafraîchissement complet : blanking actif pendant l'écriture */
	display_blanking_on(display);
	cfb_framebuffer_finalize(display);
	display_blanking_off(display);

	LOG_INF("Écran mis à jour");
	return 0;
}
