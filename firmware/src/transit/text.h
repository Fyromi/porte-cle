/*
 * Petits outils de lecture de texte pour les messages du serveur (interne au
 * dossier transit/) : ASCII, nombres, heures.
 */

#ifndef TRANSIT_TEXT_H_
#define TRANSIT_TEXT_H_

#include <stddef.h>
#include <stdint.h>

/*
 * Copie len octets de src dans dst en ASCII pur (les polices de l'écran
 * n'ont que l'ASCII) : accents français retirés, autres caractères -> '?'.
 * Toujours terminé par '\0', coupé à dst_size - 1 caractères.
 */
void text_copy_ascii(char *dst, size_t dst_size, const char *src, size_t len);

/*
 * Lit un nombre décimal (3 chiffres au plus) à partir de s[*k] et avance *k.
 * Renvoie le nombre de chiffres lus (0 : pas de nombre).
 */
size_t text_read_number(const char *s, size_t len, size_t *k, unsigned int *value);

/* Lit "HH:MM" ou "HH:MM:SS" (len octets) en secondes depuis minuit. 0 ou -EINVAL. */
int text_parse_time(const char *s, size_t len, int32_t *sec_of_day);

#endif /* TRANSIT_TEXT_H_ */
