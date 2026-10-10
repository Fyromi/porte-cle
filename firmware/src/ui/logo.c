#include "logo.h"
#include "draw.h"
#include "shapes.h"

#include <ctype.h>
#include <stdint.h>
#include <string.h>

#define LOGO_RADIUS  (LOGO_HEIGHT / 2)
#define BOX_PADDING  5

enum line_kind {
	LINE_METRO,
	LINE_RER,
	LINE_OTHER,
};

/* Type de ligne et texte à écrire dans le logo */
static enum line_kind line_kind(const char *line, const char **label)
{
	*label = line;

	if (line[0] == 'M' && isdigit((unsigned char)line[1])) {
		*label = line + 1;
		return LINE_METRO;
	}

	if (strncmp(line, "RER ", 4) == 0 && line[4] != '\0') {
		*label = line + 4;
		return LINE_RER;
	}

	if (line[0] >= 'A' && line[0] <= 'E' && line[1] == '\0') {
		return LINE_RER;
	}

	return LINE_OTHER;
}

/* Texte centré sur (cx, cy) */
static void draw_centered(const char *label, int16_t cx, int16_t cy)
{
	draw_text(FONT_SMALL, label, cx - draw_text_width(FONT_SMALL, label) / 2,
		  cy - FONT_SMALL_HEIGHT / 2);
}

int16_t logo_draw(const char *line, int16_t x, int16_t cy)
{
	const char *label;
	int16_t cx = x + LOGO_RADIUS;
	int16_t box_w;

	switch (line_kind(line, &label)) {
	case LINE_METRO:
		/* Texte noir puis disque inversé : rond noir, texte blanc */
		draw_centered(label, cx, cy);
		shape_invert_disc(cx, cy, LOGO_RADIUS);
		return LOGO_HEIGHT;
	case LINE_RER:
		shape_thick_circle(cx, cy, LOGO_RADIUS);
		draw_centered(label, cx, cy);
		return LOGO_HEIGHT;
	default:
		box_w = draw_text_width(FONT_SMALL, label) + 2 * BOX_PADDING;
		shape_rounded_box(x, cy - LOGO_RADIUS, box_w, LOGO_HEIGHT);
		draw_centered(label, x + box_w / 2, cy);
		return box_w;
	}
}
