#include "draw.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>

#include <zephyr/device.h>
#include <zephyr/display/cfb.h>

static const struct device *const display = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));

// je te conseille plutot se type d'écriture qui te simplifiera l'ecriture de ton code:
// typedef struct {
//   uint8_t idx;
//   uint8_t width;
// } font_info_t;
// static font_info_t fonts[FONT_COUNT];
static struct {
	uint8_t idx;
	uint8_t width;
} fonts[FONT_COUNT];

static int find_font(uint8_t height, enum draw_font font)
{
	int count = cfb_get_numof_fonts(display);

	for (int i = 0; i < count; i++) { // on ne declare pas de variable dans la boucle for, c'est a declarer en debut de fonction avec un nom explicite pour que ce soit plus lisible et plus facile à maintenir.
		uint8_t w;
		uint8_t h;

		if (cfb_get_font_size(display, i, &w, &h) == 0 && h == height) {
			fonts[font].idx = i; // Probleme de type, un int ne peux pas convenir dans un uint8_t. Il faut faire attention aux types de données que l'on utilise pour éviter les erreurs de compilation et les comportements inattendus à l'exécution.
			fonts[font].width = w;
			return 0;
		}
	}

	return -ENOENT;
}

// ta fonction s'appel draw init mais elle ne fait pas que de l'initialisation, elle trouve les polices et les stocke dans un tableau. Il serait plus clair de renommer la fonction en find_fonts ou load_fonts pour refléter son rôle réel.
int draw_init(void)
{
	// separe les appels de fonction et les conditions pour plus de lisibilité et de facilité de débogage.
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

	if (strlen(buf) > max_chars) { // on evite absolument l'emploi de strlen, il existe par exemple strnlen qui est plus sûr et plus efficace pour éviter les dépassements de tampon et les erreurs de segmentation. En plus juste avant tu as fait un snprintf qui te permet de savoir combien de caractères ont été écrits dans le buffer, donc tu peux utiliser cette valeur pour savoir si le texte a été tronqué ou non.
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
