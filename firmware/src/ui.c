/*
 * Mise en page :
 *
 *   +--------------------------------------------+
 *   | (1)  Chateau de Vincennes                  |  logo + direction
 *   |============================================|
 *   |      2 min          |      6 min           |  2 prochains passages
 *   |                                            |
 *   | Nation                                     |  arrêt
 *   +--------------------------------------------+
 */

#include "ui.h"
#include "draw.h"
#include "logo.h"

#include <stdio.h>

#include <zephyr/device.h>
#include <zephyr/display/cfb.h>
#include <zephyr/drivers/display.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(ui, CONFIG_APP_LOG_LEVEL);

#define MARGIN        4
#define LOGO_CENTER_Y 14
#define HEADER_LINE_Y 30
#define DEPARTURE_Y   50
#define FOOTER_Y    104
#define UNIT_GAP    6

static const struct device *const display = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));

static unsigned int updates_since_full;

/*
 * En-tête blanc : logo de la ligne puis direction, souligné d'un trait épais.
 * (Un bandeau noir inversait aussi les logos, qui disparaissaient dedans.)
 */
static void draw_header(const struct transit_fav *fav, int16_t width)
{
	char cut[TRANSIT_DIR_LEN];
	int16_t x = MARGIN + logo_draw(fav->line, MARGIN, LOGO_CENTER_Y) + 8;

	draw_fit(cut, sizeof(cut), fav->direction, FONT_SMALL, width - x - MARGIN);
	draw_text(FONT_SMALL, cut, x, LOGO_CENTER_Y - FONT_SMALL_HEIGHT / 2);

	draw_line(0, HEADER_LINE_Y, width - 1, HEADER_LINE_Y);
	draw_line(0, HEADER_LINE_Y + 1, width - 1, HEADER_LINE_Y + 1);
}

static void draw_departure(int16_t minutes, int16_t col_x, int16_t col_w)
{
	char text[12] = "--";
	int16_t w;

	if (minutes != TRANSIT_NO_DEPARTURE) {
		snprintf(text, sizeof(text), "%d min", minutes);
	}

	w = draw_text_width(FONT_BIG, text);
	draw_text(FONT_BIG, text, col_x + (col_w - w) / 2, DEPARTURE_Y);
}

static void draw_fav(const struct transit_fav *fav)
{
	int16_t width = draw_screen_width();

	draw_header(fav, width);
	draw_departure(fav->minutes[0], 0, width / 2);
	draw_departure(fav->minutes[1], width / 2, width / 2);
	draw_line(width / 2, HEADER_LINE_Y + 12, width / 2, FOOTER_Y - 12);
	draw_text(FONT_SMALL, fav->stop, MARGIN, FOOTER_Y);
}

/* Partiel la plupart du temps, complet de temps en temps (efface les traces) */
static int refresh(void)
{
	bool full = updates_since_full >= CONFIG_APP_FULL_REFRESH_EVERY;
	int err;

	if (full) {
		display_blanking_on(display);
	}
	err = cfb_framebuffer_finalize(display);
	if (full) {
		display_blanking_off(display);
	}

	updates_since_full = full ? 0 : updates_since_full + 1;
	return err;
}

int ui_render(const struct transit_fav *fav)
{
	cfb_framebuffer_clear(display, false);
	draw_fav(fav);
	return refresh();
}

int ui_init(void)
{
	int err;

	if (!device_is_ready(display)) {
		return -ENODEV;
	}

	if (display_set_pixel_format(display, PIXEL_FORMAT_MONO10) != 0 &&
	    display_set_pixel_format(display, PIXEL_FORMAT_MONO01) != 0) {
		return -ENOTSUP;
	}

	err = cfb_framebuffer_init(display);
	if (!err) {
		err = draw_init();
	}

	/* Le premier affichage sera un rafraîchissement complet */
	updates_since_full = CONFIG_APP_FULL_REFRESH_EVERY;
	return err;
}
