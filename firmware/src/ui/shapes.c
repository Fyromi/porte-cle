#include "shapes.h"
#include "draw.h"

#include <stdlib.h>

#include <zephyr/device.h>
#include <zephyr/display/cfb.h>

#define CORNER_RADIUS 3

static const struct device *const display = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));

int16_t shape_disc_half_width(int16_t r, int16_t dy)
{
	int16_t dx = 0;

	while ((dx + 1) * (dx + 1) + dy * dy <= r * r) {
		dx++;
	}

	return (dy * dy > r * r) ? -1 : dx;
}

void shape_invert_disc(int16_t cx, int16_t cy, int16_t r)
{
	/* Une ligne de pixels à la fois, de la largeur du disque à cette hauteur */
	for (int16_t dy = -r; dy <= r; dy++) {
		int16_t dx = shape_disc_half_width(r, dy);

		cfb_invert_area(display, cx - dx, cy + dy, 2 * dx + 1, 1);
	}
}

void shape_invert_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1)
{
	int16_t steps = MAX(abs(x1 - x0), abs(y1 - y0));

	/* Un pixel par pas sur l'axe le plus long : aucun pixel inversé deux fois */
	for (int16_t i = 0; i <= steps; i++) {
		int16_t x = steps ? x0 + (x1 - x0) * i / steps : x0;
		int16_t y = steps ? y0 + (y1 - y0) * i / steps : y0;

		cfb_invert_area(display, x, y, 1, 1);
	}
}

void shape_thick_circle(int16_t cx, int16_t cy, int16_t r)
{
	struct cfb_position center = {cx, cy};

	cfb_draw_circle(display, &center, r);
	cfb_draw_circle(display, &center, r - 1);
}

/* Contour d'1 pixel, coins coupés en diagonale */
static void rounded_outline(int16_t x, int16_t y, int16_t w, int16_t h)
{
	const int16_t r = CORNER_RADIUS;
	const int16_t x1 = x + w - 1;
	const int16_t y1 = y + h - 1;

	draw_line(x + r, y, x1 - r, y);
	draw_line(x + r, y1, x1 - r, y1);
	draw_line(x, y + r, x, y1 - r);
	draw_line(x1, y + r, x1, y1 - r);
	draw_line(x, y + r, x + r, y);
	draw_line(x1 - r, y, x1, y + r);
	draw_line(x, y1 - r, x + r, y1);
	draw_line(x1 - r, y1, x1, y1 - r);
}

void shape_rounded_box(int16_t x, int16_t y, int16_t w, int16_t h)
{
	rounded_outline(x, y, w, h);
	rounded_outline(x + 1, y + 1, w - 2, h - 2);
}
