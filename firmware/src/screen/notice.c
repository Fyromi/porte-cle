#include "notice.h"
#include "draw.h"
#include "icons.h"
#include "layout.h"

#include <stdio.h>

#define TITLE_Y    30 // laisse la place à une ou deux lignes dessous
#define SUBTITLE_Y 80 // sous un titre en grande police, avec de l'air
#define ALONE_Y    45 // (122 - 32) / 2 : une ligne seule, centrée en hauteur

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
	draw_text_centered(FONT_BIG, "En charge", width / 2, ALONE_Y);
}

void notice_forgotten(int16_t width)
{
	draw_text_centered(FONT_BIG, "Appairage", width / 2, TITLE_Y - 10);
	draw_text_centered(FONT_SMALL, "efface. Sur l'iPhone :", width / 2, SUBTITLE_Y - 18);
	draw_text_centered(FONT_SMALL, "oublier PorteCle", width / 2, SUBTITLE_Y);
}

/* Nuit : rien ne change jusqu'au matin, donc ni heure ni minutes */
void notice_night(int16_t width)
{
	char resume[24];

	snprintf(resume, sizeof(resume), "Reprise a %02d:%02d", CONFIG_APP_NIGHT_END / 100,
		 CONFIG_APP_NIGHT_END % 100);

	draw_text_centered(FONT_BIG, "Bonne nuit", width / 2, TITLE_Y);
	draw_text_centered(FONT_SMALL, resume, width / 2, SUBTITLE_Y);
}
