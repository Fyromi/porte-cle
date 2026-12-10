/*
 * Logo d'une ligne, déduit de son nom (interne au dossier screen/) :
 *   "M3", "M14"    -> numéro blanc dans un rond noir   (métro)
 *   "RER B" ou "B" -> lettre noire dans un cercle      (RER)
 *   autre ("TER")  -> texte dans un rectangle à coins arrondis
 */

#ifndef SCREEN_LOGO_H_
#define SCREEN_LOGO_H_

#include <stdint.h>

#define LOGO_HEIGHT 25 // tient dans l'en-tête, au-dessus du trait

/* Dessine le logo, bord gauche en x, centré verticalement sur cy. Renvoie sa largeur. */
int16_t logo_draw(const char *line, int16_t x, int16_t cy);

#endif /* SCREEN_LOGO_H_ */
