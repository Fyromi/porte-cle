#include "gauge.h"
#include "draw.h"
#include "icons.h"

// vite ? combien de temps a t'elle ? si elle se retrouve avec 10min ca va lui poser des problemes ^^
#define BATTERY_LOW 5 // en dessous, la tension chute vite : il est temps de recharger

void gauge_draw_battery(int8_t percent, int16_t x, int16_t top, int16_t bottom)
{
	int16_t center = (top + bottom) / 2;
	int16_t half = (bottom - top) / 2;

	if (percent < 0) { // Hein ??? quand est-ce que ca arrive ?
		percent = 100;
	}

	if (percent < BATTERY_LOW) {
		icon_battery_empty(x - ICON_BATTERY_WIDTH / 2, center - ICON_BATTERY_HEIGHT / 2);
		return;
	}

	half = half * percent / 100;
	draw_line(x, center - half, x, center + half);
}
