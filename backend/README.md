# Backend

Serveur Go (bibliothèque standard seule). Il interroge le temps réel
d'Île-de-France Mobilités (API PRIM), envoie les horaires au porte-clé par
bark-server, et sert la page web (`frontend/`, embarquée dans le binaire).

## En bref

- Toutes les 30 s (sauf de 00:00 à 05:58), il lit les prochains passages de
  chaque arrêt choisi.
- Il envoie un panneau quand l'un de ses 2 prochains passages bouge, quand
  un passage est supprimé ou ajouté, ou quand il n'en reste que 2. Au plus un
  envoi par minute et par panneau, 10 s au moins entre deux messages sur une
  même place.
- Sans envoi depuis 5 min, il renvoie un panneau, chacun son tour.
- À 05:59, il envoie tous les panneaux.
- La liste des panneaux est dans `favoris.json` (dossier `DATA_DIR`).

## Le message envoyé

Une notification Bark silencieuse par panneau, id `horaires-<i>` :

```
PC3;HH:MM:SS;i/n;ligne|arret|direction|HH:MM,HH:MM,...
```

- `HH:MM:SS` : heure d'envoi (heure de Paris) ;
- `i/n` : panneau `i` d'une liste de `n` (25 au plus) ;
- `ligne|arret|direction` : en ASCII, sans `|`, `;` ni `,` ;
- les passages : heures de Paris coupées à la minute, triées, 6 au plus,
  `-` si aucun.

Liste vide : `PC3;HH:MM:SS;0/0`, rien après.

## Arborescence

```
backend/
├── main.go, config.go, serveur.go   démarrage, variables d'environnement, HTTP
├── Dockerfile
└── internal/
    ├── idfm/       API PRIM : temps réel (SIRI Lite), lignes et arrêts (Navitia)
    ├── pc3/        fabrication des messages PC3
    ├── envoi/      quand envoyer quoi : cycle, règles, nuit, pannes
    ├── bark/       client de bark-server (/push, /ping)
    ├── favoris/    favoris.json : modèle, validation, ASCII, écriture atomique
    ├── heure/      heure de Paris
    └── api/        routes HTTP de la page
```

## Routes HTTP

| Route | Rôle |
|---|---|
| `GET /api/favoris` | la liste des panneaux |
| `PUT /api/favoris` | remplace la liste ; elle part au porte-clé 3,5 s après la dernière modification |
| `GET /api/reseaux` | réseaux et onglets de lignes |
| `GET /api/lignes?reseau=idfm&onglet=rer[&q=21]` | lignes d'un onglet |
| `GET /api/arrets?ligne_refs=a,b` | arrêts des lignes |
| `GET /api/directions?arret_ref=...&ligne_refs=a,b` | terminus annoncés à cet arrêt |
| `GET /api/etat` | état du service (`ok`, `nuit`, `panne_idfm`, `panne_interne`) |
| `POST /api/envoyer` | renvoie tous les panneaux tout de suite |

## Variables d'environnement

| Variable | Défaut | Rôle |
|---|---|---|
| `IDFM_API_KEY` | (obligatoire) | jeton PRIM, secret |
| `IDFM_QUOTA_JOUR` | `1000` | quota de la requête unitaire PRIM |
| `BARK_DEVICE_KEY` | (obligatoire) | clé d'appareil Bark de l'iPhone, secret |
| `BARK_URL` | `http://bark:8080` | bark-server |
| `DATA_DIR` | `/data` | dossier de `favoris.json` |
| `ADRESSE` | `:3000` | écoute HTTP |

Les secrets ne vont que dans le `.env`, jamais dans Git
(modèle : `deploy/env.example`).

## Tests

Depuis la racine du dépôt, sans installer Go :

```bash
podman run --rm -v "$PWD":/src:Z -w /src -e GOCACHE=/src/.cache/go \
  docker.io/library/golang:1.25-alpine go test ./...
```

## Lancer en local

Un `.env` à la racine (ignoré par Git), avec `BARK_URL=http://127.0.0.1:1`
pour ne rien envoyer, puis :

```bash
mkdir -p data
podman build -f backend/Dockerfile -t porte-cle-backend .
podman run --rm -p 127.0.0.1:3000:3000 -v "$PWD/data":/data:Z \
  --userns=keep-id --user "$(id -u):$(id -g)" \
  --env-file .env -e TZ=Europe/Paris porte-cle-backend
```

La page est sur http://localhost:3000.

## Déployer

Copier `deploy/env.example` en `deploy/.env` et le remplir, puis :

```bash
cd deploy && sudo docker compose up -d --build
```

Il faut un bark-server joignable (`BARK_URL`). Les tests passent pendant la
construction de l'image.
