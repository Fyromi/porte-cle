/*
 * Primitives de dessin sur le framebuffer de l'écran (interne au dossier screen/).
 * Seul fichier du dossier qui dessine dans le framebuffer (CFB de Zephyr) ;
 * les autres passent par ici. Rien n'est envoyé à l'écran ici : voir
 * screen_render().
 */

#ifndef SCREEN_DRAW_H_
#define SCREEN_DRAW_H_

#include <stddef.h>
#include <stdint.h>

enum draw_font {
	FONT_SMALL, /* 10 x 16 px */
	FONT_BIG,   /* 20 x 32 px */
	FONT_COUNT,
};

#define FONT_SMALL_HEIGHT 16
#define FONT_BIG_HEIGHT   32

/* Trouve les polices (après cfb_framebuffer_init) */
int draw_init(void);

uint16_t draw_screen_width(void);

/* Efface tout le framebuffer (blanc) */
void draw_clear(void);

/* Texte en gras (dessiné deux fois, décalé d'un pixel) */
void draw_text(enum draw_font font, const char *text, int16_t x, int16_t y);
int16_t draw_text_width(enum draw_font font, const char *text);

/* Texte en gras centré horizontalement sur cx, son haut en y */
void draw_text_centered(enum draw_font font, const char *text, int16_t cx, int16_t y);

/* Copie text dans buf, coupé (avec '.') pour tenir dans max_w pixels */
const char *draw_fit(char *buf, size_t size, const char *text, enum draw_font font,
		     int16_t max_w);

void draw_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1);

/* Cercle d'1 pixel d'épaisseur */
void draw_circle(int16_t cx, int16_t cy, int16_t r);

/* Inverse noir <-> blanc le rectangle w x h, coin haut gauche en (x, y) */
void draw_invert(int16_t x, int16_t y, uint16_t w, uint16_t h);

#endif /* SCREEN_DRAW_H_ */
