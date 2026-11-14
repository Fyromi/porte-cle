/*
 * Affichage e-ink : ce que l'application en voit. Elle remplit une
 * struct ui_view (view.c), ui_render() dessine et rafraîchit l'écran
 * seulement si le contenu a changé.
 */

#ifndef UI_H_
#define UI_H_

#include <stdbool.h>
#include <stdint.h>

#include "transit/transit.h"

/* Tout ce qu'il faut pour dessiner un écran */
struct ui_view {
	const struct transit_fav *fav; /* NULL : rien à afficher */
	bool empty_list;               /* fav NULL car la liste du serveur est vide */
	int16_t next_min[2];           /* minutes avant les 2 prochains passages */
	char time[6];                  /* heure actuelle "HH:MM" */
	bool connected;                /* iPhone connecté, notifications actives */
	bool stale;                    /* dernier message trop ancien */
	bool night;                    /* nuit : "Bonne nuit", écran figé */
	bool charging;                 /* recharge : "En charge" sur tout l'écran */
	bool forgotten;                /* iPhone oublié : confirmation sur tout l'écran */
	int8_t battery;                /* batterie en %, négatif si inconnue */
};

int ui_init(void);

/* Redessine l'écran, seulement si le contenu a changé */
int ui_render(const struct ui_view *view);

/* Affiche un texte brut sur tout l'écran (diagnostic), lignes séparées par '\n' */
int ui_render_text(const char *text);

#endif /* UI_H_ */
