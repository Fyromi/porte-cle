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
  temps restant avant chaque passage. Pas d'app iOS à écrire.

```
+--------------------------------------------+
| (1)  Chateau de Vincennes                  |
|============================================|
|      2 min          |      6 min           |
|                                            |
| Nation                             17:18   |
+--------------------------------------------+
```

## Le dépôt

```
backend/        serveur Go : temps réel IDFM, règles d'envoi, envoi à Bark, API de la page
frontend/       page web (web app pour l'iPhone) pour choisir et ordonner les panneaux
deploy/         docker-compose générique et modèle de .env
firmware/       firmware du porte-clé (Zephyr, nRF Connect SDK)
materiel/pcb/   projet KiCad : schéma, PCB, bibliothèques, fichiers de fabrication
```
