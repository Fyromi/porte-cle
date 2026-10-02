#include "demo.h"

/* Intervalle entre deux trains de chaque favori, en minutes */
static const int16_t interval[] = {4, 10, 15};

static struct transit_fav favs[] = {
	{"M1", "Nation", "Chateau de Vincennes", {2, 6}},
	{"RER A", "Chatelet-Les Halles", "Marne-la-Vallee", {7, 17}},
	{"TER", "Gare de l'Est", "Meaux", {12, 27}},
};

#define FAV_COUNT (sizeof(favs) / sizeof(favs[0]))

static unsigned int current;

void demo_tick(void)
{
	for (unsigned int i = 0; i < FAV_COUNT; i++) {
		for (int k = 0; k < 2; k++) {
			favs[i].minutes[k]--;
			if (favs[i].minutes[k] < 0) {
				favs[i].minutes[k] += 2 * interval[i];
			}
		}
	}
}

void demo_next(void)
{
	current = (current + 1) % FAV_COUNT;
}

void demo_prev(void)
{
	current = (current + FAV_COUNT - 1) % FAV_COUNT;
}

const struct transit_fav *demo_current(void)
{
	return &favs[current];
}
