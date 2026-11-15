#include "transit.h"
#include "text.h"

#include <errno.h>
#include <string.h>

#define BOARD_FIELD_COUNT 4

/* "17:21,17:25,..." : heures de passage. "-" ou heure invalide : ignorée. */
static void parse_departures(const char *s, size_t len, struct transit_board *board)
{
	const char *start = s;
	int32_t sec;

	board->departure_count = 0;

	for (size_t i = 0; i <= len && board->departure_count < TRANSIT_MAX_DEPARTURES; i++) {
		if (i < len && s[i] != ',') {
			continue;
		}
		if (text_parse_time(start, (size_t)(&s[i] - start), &sec) == 0) {
			board->departures[board->departure_count++] = (uint16_t)(sec / 60);
		}
		if (i < len) {
			start = &s[i + 1];
		}
	}
}

/* Découpe s (len octets) sur '|'. Renvoie le nombre de champs trouvés. */
static int split_fields(const char *s, size_t len, const char **field, size_t *field_len)
{
	const char *start = s;
	int n = 0;

	for (size_t i = 0; i <= len && n < BOARD_FIELD_COUNT; i++) {
		if (i == len || s[i] == '|') {
			field[n] = start;
			field_len[n] = (size_t)(&s[i] - start);
			n++;
			if (i < len) {
				start = &s[i + 1];
			}
		}
	}

	return n;
}

static int parse_board(const char *s, size_t len, struct transit_board *board)
{
	const char *f[BOARD_FIELD_COUNT];
	size_t n[BOARD_FIELD_COUNT];

	if (split_fields(s, len, f, n) != BOARD_FIELD_COUNT) {
		return -EINVAL;
	}

	text_copy_ascii(board->line, sizeof(board->line), f[0], n[0]);
	text_copy_ascii(board->stop, sizeof(board->stop), f[1], n[1]);
	text_copy_ascii(board->direction, sizeof(board->direction), f[2], n[2]);
	parse_departures(f[3], n[3], board);

	return 0;
}

/* Longueur du segment qui commence en s et se termine au prochain ';' */
static size_t segment_len(const char *s)
{
	const char *end = strchr(s, ';');

	return end ? (size_t)(end - s) : strlen(s);
}

/* Passe au segment suivant (après le ';'). Renvoie false s'il n'y en a pas. */
static bool next_segment(const char **p, size_t *len)
{
	*p += *len;
	if (**p != ';') {
		return false;
	}

	(*p)++;
	*len = segment_len(*p);
	return true;
}

/* "2/4" : panneau 2 d'une liste de 4 ; "0/0" : liste vide */
static int parse_position(const char *s, size_t len, struct transit_update *out)
{
	size_t k = 0;
	unsigned int i;
	unsigned int n;
	bool empty;

	if (!text_read_number(s, len, &k, &i) || k >= len || s[k++] != '/' ||
	    !text_read_number(s, len, &k, &n) || k != len) {
		return -EINVAL;
	}

	empty = (i == 0 && n == 0);
	if (!empty && (i < 1 || i > n || n > TRANSIT_MAX_BOARDS)) {
		return -EINVAL;
	}

	out->index = empty ? 0 : (uint8_t)(i - 1);
	out->count = (uint8_t)n;
	return 0;
}

bool transit_is_payload(const char *msg)
{
	return strncmp(msg, TRANSIT_PREFIX, strlen(TRANSIT_PREFIX)) == 0;
}

/* "HH:MM:SS;i/n" à partir de *p : heure d'envoi et place du panneau */
static int parse_header(const char **p, size_t *len, struct transit_update *out)
{
	*len = segment_len(*p);

	if (text_parse_time(*p, *len, &out->clock_sec) || !next_segment(p, len) ||
	    parse_position(*p, *len, out)) {
		return -EINVAL;
	}

	return 0;
}

int transit_parse(const char *msg, struct transit_update *out)
{
	const char *p;
	size_t len;

	if (!transit_is_payload(msg)) {
		return -EINVAL;
	}

	memset(out, 0, sizeof(*out));
	p = msg + strlen(TRANSIT_PREFIX);
	if (parse_header(&p, &len, out)) {
		return -EINVAL;
	}

	/* Liste vide : pas de panneau après "0/0" */
	if (out->count == 0) {
		return 0;
	}

	return next_segment(&p, &len) ? parse_board(p, len, &out->board) : -EINVAL;
}

bool transit_same_board(const struct transit_board *a, const struct transit_board *b)
{
	return strcmp(a->line, b->line) == 0 &&
	       strcmp(a->stop, b->stop) == 0 &&
	       strcmp(a->direction, b->direction) == 0;
}
