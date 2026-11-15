#include "draw.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>

#include <zephyr/device.h>
#include <zephyr/display/cfb.h>

static const struct device *const display = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));

static struct {
	uint8_t idx;
	uint8_t width;
} fonts[FONT_COUNT];

static int find_font(uint8_t height, enum draw_font font)
{
	int count = cfb_get_numof_fonts(display);

	for (int i = 0; i < count; i++) {
		uint8_t w;
		uint8_t h;

		if (cfb_get_font_size(display, i, &w, &h) == 0 && h == height) {
			fonts[font].idx = i;
			fonts[font].width = w;
			return 0;
		}
	}

	return -ENOENT;
}

int draw_init(void)
{
	if (find_font(FONT_SMALL_HEIGHT, FONT_SMALL) || find_font(FONT_BIG_HEIGHT, FONT_BIG)) {
		return -ENOENT;
	}

	return 0;
}

uint16_t draw_screen_width(void)
{
	return cfb_get_display_parameter(display, CFB_DISPLAY_WIDTH);
}

void draw_clear(void)
{
	cfb_framebuffer_clear(display, false);
}

void draw_text(enum draw_font font, const char *text, int16_t x, int16_t y)
{
	/* Le CFB superpose les pixels : deux passes décalées = gras */
	cfb_framebuffer_set_font(display, fonts[font].idx);
	cfb_draw_text(display, text, x, y);
	cfb_draw_text(display, text, x + 1, y);
}

int16_t draw_text_width(enum draw_font font, const char *text)
{
	return strlen(text) * fonts[font].width + 1;
}

void draw_text_centered(enum draw_font font, const char *text, int16_t cx, int16_t y)
{
	draw_text(font, text, cx - draw_text_width(font, text) / 2, y);
}

const char *draw_fit(char *buf, size_t size, const char *text, enum draw_font font,
		     int16_t max_w)
{
	size_t max_chars = (max_w > 1) ? (size_t)(max_w - 1) / fonts[font].width : 0;

	snprintf(buf, size, "%s", text);

	if (strlen(buf) > max_chars) {
		buf[max_chars] = '\0';
		if (max_chars > 0) {
			buf[max_chars - 1] = '.';
		}
	}

	return buf;
}

void draw_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1)
{
	struct cfb_position a = {x0, y0};
	struct cfb_position b = {x1, y1};

	cfb_draw_line(display, &a, &b);
}

void draw_circle(int16_t cx, int16_t cy, int16_t r)
{
	struct cfb_position center = {cx, cy};

	cfb_draw_circle(display, &center, r);
}

void draw_invert(int16_t x, int16_t y, uint16_t w, uint16_t h)
{
	cfb_invert_area(display, x, y, w, h);
}
