/*
 * Mise en page de l'écran (interne au dossier screen/) : en haut le logo de
 * la ligne et la direction, au milieu les 2 prochains passages, en bas
 * l'arrêt et l'heure.
 *
 * L'heure est remplacée par un symbole Bluetooth barré si l'iPhone n'est pas
 * connecté, ou par un nuage barré s'il n'y a plus de données depuis
 * CONFIG_APP_STALE_TIMEOUT_SEC (7 min par défaut).
 *
 * Le trait entre les 2 passages est la jauge de batterie : pleine hauteur à
 * 100 %, un point vers 5 %, puis une pile vide.
 *
 * Pendant la recharge : "En charge" sur tout l'écran. Juste après l'oubli
 * de l'iPhone : "Appairage en cours". La nuit (CONFIG_APP_NIGHT_START à
 * _END) : "Bonne nuit" et l'heure de reprise.
 */

#ifndef SCREEN_PAGE_H_
#define SCREEN_PAGE_H_

#include "screen.h"

/* Page à montrer, de la plus prioritaire à la moins prioritaire */
enum page_kind {
	PAGE_CHARGING,   /* "En charge" */
	PAGE_FORGOTTEN,  /* "Appairage en cours" */
	PAGE_WAITING,    /* pas encore de panneau : attente ou liste vide */
	PAGE_NIGHT,      /* "Bonne nuit" */
	PAGE_DEPARTURES, /* les horaires */
};

/* En bas à droite de la page des horaires */
enum page_status {
	STATUS_NO_BLUETOOTH, /* iPhone absent : Bluetooth barré */
	STATUS_NO_DATA,      /* plus de données : nuage barré */
	STATUS_TIME,         /* tout va bien : l'heure */
};

/*
 * Choix de la page et du statut : utilisés pour dessiner, et par screen.c pour
 * savoir si l'image a changé. Un seul endroit décide, les deux restent
 * d'accord.
 */
enum page_kind page_kind(const struct screen_view *view);
enum page_status page_status(const struct screen_view *view);

/* Dessine la vue dans le framebuffer (sans l'envoyer à l'écran) */
void page_draw(const struct screen_view *view);

#endif /* SCREEN_PAGE_H_ */
