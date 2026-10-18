#include "transit.h"
#include "text.h"

#include <errno.h>
#include <string.h>

#define FAV_FIELD_COUNT 4

/* "2,6" : minutes avant les 2 prochains passages. "-" ou nombre invalide : pas de passage. */
static void parse_minutes(const char *s, size_t len, struct transit_fav *fav)
{
	size_t k = 0;

	for (int i = 0; i < 2; i++) {
		unsigned int value;

		fav->minutes[i] = TRANSIT_NO_DEPARTURE;
		if (k < len && text_read_number(s, len, &k, &value) > 0) {
			fav->minutes[i] = (int16_t)value;
		}
		while (k < len && s[k] != ',') {
			k++;
		}
		k++;
	}
}

/* Découpe s (len octets) sur '|'. Renvoie le nombre de champs trouvés. */
static int split_fields(const char *s, size_t len, const char **field, size_t *field_len)
{
	const char *start = s;
	int n = 0;

	for (size_t i = 0; i <= len && n < FAV_FIELD_COUNT; i++) {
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

static int parse_fav(const char *s, size_t len, struct transit_fav *fav)
{
	const char *f[FAV_FIELD_COUNT];
	size_t n[FAV_FIELD_COUNT];

	if (split_fields(s, len, f, n) != FAV_FIELD_COUNT) {
		return -EINVAL;
	}

	text_copy_ascii(fav->line, sizeof(fav->line), f[0], n[0]);
	text_copy_ascii(fav->stop, sizeof(fav->stop), f[1], n[1]);
	text_copy_ascii(fav->direction, sizeof(fav->direction), f[2], n[2]);
	parse_minutes(f[3], n[3], fav);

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

bool transit_is_payload(const char *msg)
{
	return strncmp(msg, TRANSIT_PREFIX, strlen(TRANSIT_PREFIX)) == 0;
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
	len = segment_len(p);

	/* Un favori par segment, jusqu'à la fin du message */
	do {
		if (out->count < TRANSIT_MAX_FAVS && parse_fav(p, len, &out->favs[out->count]) == 0) {
			out->count++;
		}
	} while (next_segment(&p, &len));

	return out->count > 0 ? 0 : -EINVAL;
}

bool transit_same_fav(const struct transit_fav *a, const struct transit_fav *b)
{
	return strcmp(a->line, b->line) == 0 &&
	       strcmp(a->stop, b->stop) == 0 &&
	       strcmp(a->direction, b->direction) == 0;
}
