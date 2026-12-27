#include "icons.h"
#include "draw.h"
#include "shapes.h"

#include <stdint.h>

#include <zephyr/sys/util.h>

#define BATTERY_TERMINAL_ROWS 3 // la borne + de la pile

// J'ai comme l'impression que cette deifinition peut etre remplacé par une variable static, tout depend maintenant de si tu le fais car
// tu manques de mêmoire ou si tu te prends juste la tete en plus du risque de faire des erreurs et ralentir ton process.
void icon_no_bluetooth(int16_t x, int16_t y)
{
	const int16_t c = x + ICON_NO_BT_WIDTH / 2;
	const int16_t bottom = y + ICON_NO_BT_HEIGHT - 1;

	/* Rune Bluetooth : trait vertical et deux pointes à droite */
	draw_line(c, y, c, bottom);
	draw_line(c, y, c + 4, y + 4);
	draw_line(c + 4, y + 4, c - 4, bottom - 4);
	draw_line(c, bottom, c + 4, bottom - 4);
	draw_line(c + 4, bottom - 4, c - 4, y + 4);

	/* Barre en travers, 2 pixels d'épaisseur */
	draw_line(x, y, x + ICON_NO_BT_WIDTH - 2, bottom);
	draw_line(x + 1, y, x + ICON_NO_BT_WIDTH - 1, bottom);
}

/* Nuage = trois disques + une base plate, en pixels relatifs à l'icône */
static const struct {
	int8_t cx;
	int8_t cy;
	int8_t r;
} cloud_discs[] = {{6, 9, 5}, {11, 6, 6}, {16, 9, 4}};

#define CLOUD_ROWS       15 // le nuage fait 15 px de haut
#define CLOUD_BASE_ROW   9 // à partir d'ici, une base plate sous les disques
#define CLOUD_BASE_LEFT  6 // du centre du premier disque...
#define CLOUD_BASE_RIGHT 16 // ... au centre du dernier

/* Nuage plein, ligne de pixels par ligne de pixels */
static void fill_cloud(int16_t x, int16_t y)
{
	for (int16_t row = 0; row < CLOUD_ROWS; row++) {
		int16_t left = row >= CLOUD_BASE_ROW ? CLOUD_BASE_LEFT : INT16_MAX;
		int16_t right = row >= CLOUD_BASE_ROW ? CLOUD_BASE_RIGHT : INT16_MIN;

		for (size_t i = 0; i < ARRAY_SIZE(cloud_discs); i++) {
			int16_t hw = shape_disc_half_width(cloud_discs[i].r, row - cloud_discs[i].cy);

			if (hw >= 0) {
				left = MIN(left, cloud_discs[i].cx - hw);
				right = MAX(right, cloud_discs[i].cx + hw);
			}
		}

		if (left <= right) {
			draw_line(x + left, y + row, x + right, y + row);
		}
	}
}

void icon_no_data(int16_t x, int16_t y)
{
	const int16_t bottom = y + ICON_NO_DATA_HEIGHT - 1;

	fill_cloud(x, y);

	/* Barre inversée : blanche sur le nuage, noire autour */
	shape_invert_line(x, y, x + ICON_NO_DATA_WIDTH - 2, bottom);
	shape_invert_line(x + 1, y, x + ICON_NO_DATA_WIDTH - 1, bottom);
}

/* Borne + en haut, puis le corps, vide */
void icon_battery_empty(int16_t x, int16_t y)
{
	const int16_t right = x + ICON_BATTERY_WIDTH - 1;
	const int16_t bottom = y + ICON_BATTERY_HEIGHT - 1;
	const int16_t body_y = y + BATTERY_TERMINAL_ROWS;

	for (int16_t row = 0; row < BATTERY_TERMINAL_ROWS; row++) {
		draw_line(x + 3, y + row, right - 3, y + row);
	}

	draw_line(x, body_y, right, body_y);
	draw_line(x, bottom, right, bottom);
	draw_line(x, body_y, x, bottom);
	draw_line(right, body_y, right, bottom);
}
