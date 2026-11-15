#include "boards.h"
#include "clock.h"

#include <stddef.h>

static struct transit_board boards[TRANSIT_MAX_BOARDS];
static int32_t sent_at[TRANSIT_MAX_BOARDS]; /* heure d'envoi du message de chaque case */
static bool filled[TRANSIT_MAX_BOARDS];
static uint8_t count;

/* Message le plus récent rangé, pour reconnaître les restes d'une ancienne liste */
static int32_t latest_sec;
static bool has_latest;

/*
 * Panneau affiché, retenu par son identité (ligne, arrêt, direction) et pas par
 * sa place : il reste affiché si la liste est réordonnée. Seuls les boutons le
 * changent. selected : sa case, ou la case montrée s'il n'est pas (ou plus) là.
 */
static struct transit_board shown;
static bool has_shown;
static uint8_t selected;

/* msg_sec envoyé avant ref_sec ? (passage de minuit compris) */
static bool sent_before(int32_t msg_sec, int32_t ref_sec)
{
	int32_t behind = (ref_sec - msg_sec + CLOCK_SEC_PER_DAY) % CLOCK_SEC_PER_DAY;

	return behind > 0 && behind < CLOCK_SEC_PER_DAY / 2;
}

static bool is_stale(const struct transit_update *u)
{
	if (filled[u->index] && sent_before(u->clock_sec, sent_at[u->index])) {
		return true;
	}

	/* Une liste d'une autre taille, plus ancienne que le dernier message : ancienne liste */
	return has_latest && u->count != count && sent_before(u->clock_sec, latest_sec);
}

/* La liste passe à n panneaux : les cases en trop sont vidées */
static void resize(uint8_t n)
{
	for (uint8_t i = n; i < count; i++) {
		filled[i] = false;
	}

	count = n;
	if (selected >= count) {
		selected = 0;
	}
}

/* Case où se trouve le panneau affiché, s'il est dans la liste */
static bool find_shown(uint8_t *index)
{
	for (uint8_t i = 0; has_shown && i < count; i++) {
		if (filled[i] && transit_same_board(&boards[i], &shown)) {
			*index = i;
			return true;
		}
	}

	return false;
}

/* Avance de dir cases (+1 ou -1), en sautant les cases pas encore reçues */
static void step(int dir)
{
	for (uint8_t k = 0; k < count; k++) {
		selected = (uint8_t)((selected + count + dir) % count);
		if (filled[selected]) {
			return;
		}
	}
}

void boards_select_shown(void)
{
	if (find_shown(&selected)) {
		return;
	}

	if (count > 0 && !filled[selected]) {
		step(1);
	}

	if (count > 0 && filled[selected] && !has_shown) {
		shown = boards[selected];
		has_shown = true;
	}
}

bool boards_apply(const struct transit_update *u)
{
	if (is_stale(u)) {
		return false;
	}

	resize(u->count);
	if (u->count > 0) {
		boards[u->index] = u->board;
		sent_at[u->index] = u->clock_sec;
		filled[u->index] = true;
	}

	if (!has_latest || !sent_before(u->clock_sec, latest_sec)) {
		latest_sec = u->clock_sec;
		has_latest = true;
	}

	return true;
}

/* Bouton : passe au panneau suivant (+1) ou précédent (-1) et le retient */
static void move(int dir)
{
	if (count == 0) {
		return;
	}

	(void)find_shown(&selected);
	step(dir);
	if (filled[selected]) {
		shown = boards[selected];
		has_shown = true;
	}

	boards_select_shown();
}

void boards_next(void)
{
	move(1);
}

void boards_prev(void)
{
	move(-1);
}

bool boards_list_empty(void)
{
	return has_latest && count == 0;
}

/* Lecture seule : la case a été choisie par boards_select_shown() */
const struct transit_board *boards_current(void)
{
	return (count > 0 && filled[selected]) ? &boards[selected] : NULL;
}
