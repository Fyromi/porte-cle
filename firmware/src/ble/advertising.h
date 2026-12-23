/*
 * Annonce Bluetooth du porte-clé (interne au dossier ble/).
 *
 * Suit les recommandations d'Apple pour les accessoires : annonce rapide
 * (20 ms) pendant 30 s pour que l'iPhone retrouve vite le porte-clé, puis
 * lente (~1 s) pour économiser la batterie.
 */

#ifndef ADVERTISING_H_
#define ADVERTISING_H_

void advertising_init(void);

/* Démarre l'annonce, en rapide (démarrage, déconnexion) */
void advertising_start(void);

/* Connecté : l'annonce s'arrête d'elle-même, on annule les relances */
void advertising_connected(void);

/* Relance l'annonce sans changer de mode (objet connexion libéré) */
void advertising_resume(void);

#endif /* ADVERTISING_H_ */
