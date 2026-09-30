#include "demo.h"

/* Intervalle entre deux trains de chaque favori, en minutes */
static const int16_t interval[] = {4, 10, 15};

static struct transit_fav favs[] = {
	{"M1", "Nation", "Chateau de Vincennes", {2, 6}},
	{"RER A", "Chatelet-Les Halles", "Marne-la-Vallee", {7, 17}},
	{"TER", "Gare de l'Est", "Meaux", {12, 27}},
};

static unsigned int current;

void demo_tick(void)
{
	for (unsigned int i = 0; i < sizeof(favs) / sizeof(favs[0]); i++) {
		for (int k = 0; k < 2; k++) {
			favs[i].minutes[k]--;
			if (favs[i].minutes[k] < 0) {
				favs[i].minutes[k] += 2 * interval[i];
			}
		}
	}
}

const struct transit_fav *demo_current(void)
{
	return &favs[current];
}
