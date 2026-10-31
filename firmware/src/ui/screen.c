#include "screen.h"
#include "draw.h"
#include "gauge.h"
#include "icons.h"
#include "layout.h"
#include "logo.h"
#include "notice.h"

#include <stdio.h>

#include <zephyr/device.h>
#include <zephyr/display/cfb.h>

#define LOGO_CENTER_Y 14
#define HEADER_LINE_Y 30
#define DEPARTURE_Y   50
#define UNIT_GAP      6

static const struct device *const display = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));

static void draw_header(const struct transit_fav *fav, int16_t width)
{
	char cut[TRANSIT_DIR_LEN];
	int16_t x = LAYOUT_MARGIN + logo_draw(fav->line, LAYOUT_MARGIN, LOGO_CENTER_Y) + 8;

	draw_fit(cut, sizeof(cut), fav->direction, FONT_SMALL, width - x - LAYOUT_MARGIN);
	draw_text(FONT_SMALL, cut, x, LOGO_CENTER_Y - FONT_SMALL_HEIGHT / 2);

	draw_line(0, HEADER_LINE_Y, width - 1, HEADER_LINE_Y);
	draw_line(0, HEADER_LINE_Y + 1, width - 1, HEADER_LINE_Y + 1);
}

/* Un passage "12 min" (ou "--"), centré dans la colonne [col_x, col_x + col_w[ */
static void draw_departure(int16_t minutes, int16_t col_x, int16_t col_w)
{
	bool known = minutes != TRANSIT_NO_DEPARTURE;
	char value[8] = "--";
	int16_t value_w;
	int16_t total_w;
	int16_t x;

	if (known) {
		snprintf(value, sizeof(value), "%d", minutes);
	}

	value_w = draw_text_width(FONT_BIG, value);
	total_w = value_w + (known ? UNIT_GAP + draw_text_width(FONT_SMALL, "min") : 0);
	x = col_x + (col_w - total_w) / 2;

	draw_text(FONT_BIG, value, x, DEPARTURE_Y);
	if (known) {
		draw_text(FONT_SMALL, "min", x + value_w + UNIT_GAP,
			  DEPARTURE_Y + FONT_BIG_HEIGHT - FONT_SMALL_HEIGHT - 2);
	}
}

/*
 * En bas à droite : l'heure actuelle, ou ce qui ne va pas
 * (Bluetooth barré : iPhone absent ; nuage barré : plus de données).
 * Renvoie le x du bord gauche de ce qui a été dessiné.
 */
static int16_t draw_status(const struct ui_view *view, int16_t width)
{
	int16_t x;

	if (!view->connected) {
		x = width - LAYOUT_MARGIN - ICON_NO_BT_WIDTH;
		icon_no_bluetooth(x, LAYOUT_FOOTER_Y);
	} else if (view->stale) {
		x = width - LAYOUT_MARGIN - ICON_NO_DATA_WIDTH;
		icon_no_data(x, LAYOUT_FOOTER_Y);
	} else {
		x = width - LAYOUT_MARGIN - draw_text_width(FONT_SMALL, view->time);
		draw_text(FONT_SMALL, view->time, x, LAYOUT_FOOTER_Y);
	}

	return x;
}

static void draw_footer(const struct ui_view *view, int16_t width)
{
	char cut[TRANSIT_STOP_LEN];
	int16_t status_x = draw_status(view, width);

	draw_fit(cut, sizeof(cut), view->fav->stop, FONT_SMALL, status_x - 3 * LAYOUT_MARGIN);
	draw_text(FONT_SMALL, cut, LAYOUT_MARGIN, LAYOUT_FOOTER_Y);
}

/* Les 2 passages, séparés par la jauge de batterie */
static void draw_departures(const struct ui_view *view, int16_t width)
{
	draw_departure(view->next_min[0], 0, width / 2);
	draw_departure(view->next_min[1], width / 2, width / 2);
	gauge_draw_battery(view->battery, width / 2, HEADER_LINE_Y + 12, LAYOUT_FOOTER_Y - 12);
}

/* Écrans sans horaires (recharge, iPhone oublié, attente, nuit). Renvoie true si l'un est dessiné. */
static bool draw_notice(const struct ui_view *view, int16_t width)
{
	if (view->charging) {
		notice_charging(width);
	} else if (view->forgotten) {
		notice_forgotten(width);
	} else if (view->fav == NULL) {
		notice_waiting(view->empty_list, view->connected, width);
	} else if (view->night) {
		notice_night(width);
	} else {
		return false;
	}

	return true;
}

void screen_draw(const struct ui_view *view)
{
	int16_t width = draw_screen_width();

	cfb_framebuffer_clear(display, false);

	if (draw_notice(view, width)) {
		return;
	}

	draw_header(view->fav, width);
	draw_departures(view, width);
	draw_footer(view, width);
}
