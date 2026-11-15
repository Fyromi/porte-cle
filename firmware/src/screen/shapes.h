/*
 * Formes dessinées sur le framebuffer (interne au dossier screen/) :
 * disques et lignes inversés (noir <-> blanc), contours épais.
 */

#ifndef SCREEN_SHAPES_H_
#define SCREEN_SHAPES_H_

#include <stdint.h>

/* Demi-largeur d'un disque de rayon r à dy pixels de son centre (-1 : hors disque) */
int16_t shape_disc_half_width(int16_t r, int16_t dy);

/* Inverse noir <-> blanc un disque plein, ou une ligne d'1 pixel */
void shape_invert_disc(int16_t cx, int16_t cy, int16_t r);
void shape_invert_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1);

/* Contours de 2 pixels d'épaisseur */
void shape_thick_circle(int16_t cx, int16_t cy, int16_t r);
void shape_rounded_box(int16_t x, int16_t y, int16_t w, int16_t h);

#endif /* SCREEN_SHAPES_H_ */
