/*
 * Annonce Bluetooth du porte-clé (interne au dossier ble/).
 *
 * Suit les recommandations d'Apple pour les accessoires : annonce rapide
 * (20 ms) pendant 30 s pour que l'iPhone retrouve vite le porte-clé, puis
 * lente (~1 s) pour économiser la batterie.
 */

#ifndef ANCS_ADV_H_
#define ANCS_ADV_H_

void ancs_adv_init(void);

/* Démarre l'annonce, en rapide (démarrage, déconnexion) */
void ancs_adv_start(void);

/* Connecté : l'annonce s'arrête d'elle-même, on annule les relances */
void ancs_adv_connected(void);

#endif /* ANCS_ADV_H_ */
