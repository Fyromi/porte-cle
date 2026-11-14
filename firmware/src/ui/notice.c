#include "notice.h"
#include "draw.h"
#include "icons.h"
#include "layout.h"

#include <stdio.h>

#define TITLE_Y    30
#define SUBTITLE_Y 80
#define ALONE_Y    45

static void draw_centered(enum draw_font font, const char *text, int16_t width, int16_t y)
{
	draw_text(font, text, (width - draw_text_width(font, text)) / 2, y);
}

void notice_waiting(bool empty_list, bool connected, int16_t width)
{
	draw_text(FONT_SMALL, empty_list ? "Aucun panneau" : "En attente", 2 * LAYOUT_MARGIN,
		  TITLE_Y);
	draw_text(FONT_SMALL, empty_list ? "a afficher" : "des horaires...", 2 * LAYOUT_MARGIN,
		  TITLE_Y + 20);

	if (!connected) {
		icon_no_bluetooth(width - LAYOUT_MARGIN - ICON_NO_BT_WIDTH, LAYOUT_FOOTER_Y);
	}
}

void notice_charging(int16_t width)
{
	draw_centered(FONT_BIG, "En charge", width, ALONE_Y);
}

void notice_forgotten(int16_t width)
{
	draw_centered(FONT_BIG, "Appairage", width, TITLE_Y - 10);
	draw_centered(FONT_SMALL, "efface. Sur l'iPhone :", width, SUBTITLE_Y - 18);
	draw_centered(FONT_SMALL, "oublier PorteCle", width, SUBTITLE_Y);
}

/* Nuit : rien ne change jusqu'au matin, donc ni heure ni minutes */
void notice_night(int16_t width)
{
	char resume[24];

	snprintf(resume, sizeof(resume), "Reprise a %02d:%02d", CONFIG_APP_NIGHT_END / 100,
		 CONFIG_APP_NIGHT_END % 100);

	draw_centered(FONT_BIG, "Bonne nuit", width, TITLE_Y);
	draw_centered(FONT_SMALL, resume, width, SUBTITLE_Y);
}
