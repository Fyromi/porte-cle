#include "text.h"

#include <errno.h>

/* Lettre ASCII d'un caractère accentué UTF-8 "0xC3 c" (é = C3 A9, etc.) */
static char unaccent_c3(uint8_t c)
{
	static const struct {
		uint8_t from;
		char to;
	} table[] = {
		{0xa0, 'a'}, {0xa2, 'a'}, {0xa4, 'a'}, {0xa7, 'c'}, {0xa8, 'e'},
		{0xa9, 'e'}, {0xaa, 'e'}, {0xab, 'e'}, {0xae, 'i'}, {0xaf, 'i'},
		{0xb4, 'o'}, {0xb6, 'o'}, {0xb9, 'u'}, {0xbb, 'u'}, {0xbc, 'u'},
		{0x80, 'A'}, {0x82, 'A'}, {0x87, 'C'}, {0x88, 'E'}, {0x89, 'E'},
		{0x8a, 'E'}, {0x8e, 'I'}, {0x94, 'O'}, {0x99, 'U'}, {0x9b, 'U'},
	};

	for (size_t i = 0; i < sizeof(table) / sizeof(table[0]); i++) {
		if (table[i].from == c) {
			return table[i].to;
		}
	}

	return '?';
}

void text_copy_ascii(char *dst, size_t dst_size, const char *src, size_t len)
{
	size_t out = 0;

	for (size_t i = 0; i < len && out < dst_size - 1; i++) {
		uint8_t c = (uint8_t)src[i];

		if (c < 0x80) {
			dst[out++] = (char)c;
		} else if (c == 0xc3 && i + 1 < len) {
			dst[out++] = unaccent_c3((uint8_t)src[++i]);
		} else if (c >= 0xc0) {
			/* Début d'un autre caractère non ASCII */
			dst[out++] = '?';
		}
		/* Octets de continuation UTF-8 (0x80-0xbf) : ignorés */
	}

	dst[out] = '\0';
}

size_t text_read_number(const char *s, size_t len, size_t *k, unsigned int *value)
{
	size_t start = *k;

	*value = 0;
	while (*k < len && *k - start < 3 && s[*k] >= '0' && s[*k] <= '9') {
		*value = *value * 10 + (unsigned int)(s[*k] - '0');
		(*k)++;
	}

	return *k - start;
}

/* Nombre à deux chiffres, au plus max, ou -1 */
static int two_digits(const char *s, int max)
{
	int value;

	if (s[0] < '0' || s[0] > '9' || s[1] < '0' || s[1] > '9') {
		return -1;
	}

	value = (s[0] - '0') * 10 + (s[1] - '0');
	return value <= max ? value : -1;
}

int text_parse_time(const char *s, size_t len, int32_t *sec_of_day)
{
	int h;
	int m;
	int sec = 0;

	if ((len != 5 && len != 8) || s[2] != ':' || (len == 8 && s[5] != ':')) {
		return -EINVAL;
	}

	h = two_digits(s, 23);
	m = two_digits(s + 3, 59);
	if (len == 8) {
		sec = two_digits(s + 6, 59);
	}

	if (h < 0 || m < 0 || sec < 0) {
		return -EINVAL;
	}

	*sec_of_day = (h * 60 + m) * 60 + sec;
	return 0;
}
