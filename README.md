# Porte-clé horaires

Porte-clé à écran e-ink qui affiche les prochains passages métro / RER / train,
reçus de l'iPhone en Bluetooth. Ce dépôt contient le **backend**, le
**frontend** et le **firmware** (dossier `firmware/`).

```
API IDFM (temps réel) ─> backend ─> bark-server (existant) ─> Apple ─> iPhone ─> porte-clé
                            ▲
                        frontend (choix des panneaux)
```

## Organisation

Un fichier = un rôle. Le backend est un seul programme Go, sans dépendance
externe ; il sert aussi les pages du frontend (une image Docker, un port).

```
go.mod                      module Go (à la racine pour inclure frontend/)
backend/
├── main.go                 assemble les paquets et démarre
├── config.go, serveur.go   variables d'environnement ; serveur HTTP
├── Dockerfile              compilation + tests, puis image distroless (~10 Mo)
└── internal/
    ├── idfm/               API PRIM : temps réel (SIRI Lite), lignes et arrêts (Navitia), tri
    ├── pc3/                fabrication des messages PC3
    ├── envoi/              quand envoyer quoi : cycle par minute, règles,
    │                       nuit, contrôle, pannes, état publié pour l'API
    ├── bark/               client du bark-server existant (/push, /ping)
    ├── favoris/            favoris.json : modèle, validation, ASCII, écriture atomique
    ├── heure/              heure de Paris
    └── api/                routes HTTP, une route par fichier
frontend/
├── frontend.go             inclut les pages dans le binaire (go:embed)
├── index.html
├── manifest.json           web app : nom, icônes, plein écran (écran d'accueil)
├── icones/                 icône de l'app (180, 192, 512 px) et écrans de démarrage de
│                           l'iPhone (demarrage/)
├── css/                    base (page), composants, comportement d'app, liste des panneaux,
│                           parcours d'ajout
├── js/                     modules ES, sans framework ni compilation
│   ├── main.js             démarrage
│   ├── api.js, statut.js, favoris.js, message.js, dom.js, logo.js
│   ├── liste/              liste des panneaux : affichage, carte d'un panneau, synchronisation
│   └── ajout/              parcours en étapes : région → type de ligne → ligne, puis
│                           arrêt et direction dans un même bloc (fil d'Ariane)
└── lib/sortable.min.js     SortableJS 1.15.6 (glisser-déposer), servi localement
deploy/
├── docker-compose.yml      compose générique (backend seul)
└── env.example             modèle de .env (valeurs factices)
```

## Développer

Go n'est pas nécessaire sur la machine : tout passe par un conteneur (podman
ou docker), depuis la racine du dépôt.

Tests :
```bash
podman run --rm -v "$PWD":/src:Z -w /src -e GOCACHE=/src/.cache/go \
  docker.io/library/golang:1.25-alpine go test ./...
```

Tester la page en local : vraies données IDFM, mais **jamais la vraie clé
Bark** si un autre backend tourne déjà (le porte-clé recevrait deux listes
différentes). Bark pointe donc vers une adresse qui n'existe pas : les envois
échouent (journaux : `échec de l'envoi`), et au bout d'1 min la page affiche
« Oups, un souci de mon côté… » ; tout le reste se teste normalement.

Une seule fois, un `.env` à la racine (ignoré par Git) et le dossier de
`favoris.json` :
```bash
tee .env > /dev/null <<'EOF'
IDFM_API_KEY=<jeton PRIM>
IDFM_QUOTA_JOUR=1000000
BARK_URL=http://127.0.0.1:1
BARK_DEVICE_KEY=factice
EOF
chmod 600 .env
mkdir -p data
```

À chaque essai (construire l'image, puis la lancer ; Ctrl+C pour arrêter) :
```bash
podman build -f backend/Dockerfile -t porte-cle-backend .
podman run --rm -p 127.0.0.1:3000:3000 -v "$PWD/data":/data:Z \
  --userns=keep-id --user "$(id -u):$(id -g)" \
  --env-file .env -e TZ=Europe/Paris porte-cle-backend
```
puis ouvrir http://localhost:3000. `--userns=keep-id --user …` : le
conteneur écrit `data/favoris.json` avec ton utilisateur (podman sans root).

## Sur l'iPhone

La page s'utilise comme une application : dans Safari, ouvrir
`https://horaires.example.fr`, puis **Partager → Sur l'écran d'accueil**.
Elle s'ouvre alors en plein écran, avec son icône et le nom « Porte-clé »
(`manifest.json` et balises `apple-*` de `index.html`). Après un changement
d'icône ou de nom, supprimer l'icône de l'écran d'accueil et la rajouter :
l'iPhone ne lit ces informations qu'à l'ajout.

## Variables d'environnement

| Variable | Défaut | Rôle |
|---|---|---|
| `IDFM_API_KEY` | (obligatoire) | Jeton PRIM, secret |
| `IDFM_QUOTA_JOUR` | `1000` | Quota de la requête unitaire ; allonge le cycle s'il le faut |
| `BARK_DEVICE_KEY` | (obligatoire) | Clé d'appareil Bark de l'iPhone, secret |
| `BARK_URL` | `http://bark:8080` | bark-server |
| `DATA_DIR` | `/data` | Dossier de `favoris.json` |
| `ADRESSE` | `:3000` | Écoute HTTP dans le conteneur |
