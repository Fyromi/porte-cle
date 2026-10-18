#include "favorites.h"

#include <stddef.h>

static struct transit_update list;

/*
 * Favori affiché, retenu par son identité (ligne, arrêt, direction) et pas par
 * sa place : il reste affiché si la liste change. Seuls les boutons le
 * changent. selected : sa place, ou la place montrée s'il n'est pas (ou plus) là.
 */
static struct transit_fav shown;
static bool has_shown;
static uint8_t selected;

void favorites_apply(const struct transit_update *u)
{
	list = *u;
	if (selected >= list.count) {
		selected = 0;
	}
}

/* Place du favori affiché, s'il est dans la liste */
static bool find_shown(uint8_t *index)
{
	for (uint8_t i = 0; has_shown && i < list.count; i++) {
		if (transit_same_fav(&list.favs[i], &shown)) {
			*index = i;
			return true;
		}
	}

	return false;
}

/* Bouton : passe au favori suivant (+1) ou précédent (-1) et le retient */
static void move(int dir)
{
	if (list.count == 0) {
		return;
	}

	(void)find_shown(&selected);
	selected = (uint8_t)((selected + list.count + dir) % list.count);
	shown = list.favs[selected];
	has_shown = true;
}

void favorites_next(void)
{
	move(1);
}

void favorites_prev(void)
{
	move(-1);
}

const struct transit_fav *favorites_current(void)
{
	if (list.count == 0) {
		return NULL;
	}

	if (!find_shown(&selected)) {
		shown = list.favs[selected];
		has_shown = true;
	}

	return &list.favs[selected];
}
