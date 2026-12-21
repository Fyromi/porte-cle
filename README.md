# Porte-clé horaires

Un porte-clé à écran e-ink qui affiche en direct les prochains passages de
métro, RER et train d'Île-de-France. Il n'a ni Wi-Fi ni carte SIM : les
horaires lui arrivent par l'iPhone, en Bluetooth, sous forme de
notifications silencieuses.

```mermaid
flowchart LR
    IDFM["API temps réel IDFM"] --> B["backend Go"]
    P["page web (choix des panneaux)"] --> B
    B --> BS["bark-server"]
    BS --> APNS["serveurs Apple"]
    APNS --> IP["iPhone (app Bark)"]
    IP -- "Bluetooth (ANCS)" --> PC["porte-clé : XIAO nRF52840 + e-ink"]
```

- Le **serveur** interroge le temps réel d'Île-de-France Mobilités toutes les
  30 s et envoie, panneau par panneau, seulement ce qui a changé.
- Les messages passent par **Bark** (app iOS gratuite et son serveur) en
  notifications silencieuses : ni bannière ni son sur l'iPhone.
- Le **porte-clé** lit ces notifications en Bluetooth avec ANCS, le service
  standard d'iOS pour les accessoires, les efface, et calcule lui-même le
  temps restant avant chaque passage.
- La **page web** sert à choisir et ordonner les panneaux affichés.

![L'écran du porte-clé](ecran.png)

## Mise en route

1. **bark-server** joignable depuis le backend (le compose du dépôt ne lance
   que le backend).
2. **iPhone** : app Bark reliée au bark-server ; noter sa clé d'appareil.
3. **Backend** : remplir `deploy/.env` (jeton PRIM, clé Bark, `BARK_URL`), puis
   lancer (voir [backend/README.md](backend/README.md), « Déployer »).
4. **Porte-clé** : flasher, puis appairer l'iPhone (voir
   [firmware/README.md](firmware/README.md)).
5. **Page web** : choisir les panneaux.

## Le dépôt

| Dossier | Contenu |
|---|---|
| [firmware/](firmware/) | firmware du porte-clé (Zephyr, nRF Connect SDK) |
| [backend/](backend/) | serveur Go : temps réel IDFM, envoi à Bark, API de la page |
| [frontend/](frontend/) | page web pour choisir les panneaux, servie par le backend |
| [deploy/](deploy/) | docker-compose et modèle de `.env` |
| [materiel/pcb/](materiel/pcb/) | projet KiCad : schéma, PCB, fichiers de fabrication |

Chaque dossier a son README.
