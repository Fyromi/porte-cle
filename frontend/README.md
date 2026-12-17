# Frontend

Page web pour choisir et ordonner les panneaux du porte-clé. HTML, CSS et
JavaScript sans framework ni compilation (modules ES), plus SortableJS pour
réordonner la liste. Le backend l'embarque et la sert sur `/`.

## En bref

- **Mes panneaux** : la liste, réordonnée en glissant, une croix pour
  retirer. Chaque modification est enregistrée aussitôt et part au
  porte-clé.
- **Ajouter** : Région → Type de ligne → Ligne → Arrêt → Direction ;
  toucher une direction ajoute le panneau.
- **Synchroniser** : renvoie tous les panneaux au porte-clé.
- Un panneau d'information apparaît la nuit ou en cas de panne.
- Installable sur l'écran d'accueil de l'iPhone (Safari → Partager → Sur
  l'écran d'accueil) : plein écran, icône, écrans de démarrage.

## Arborescence

```
frontend/
├── index.html
├── manifest.json        web app : nom, icônes, plein écran
├── frontend.go          embarque la page dans le binaire du backend
├── css/                 base, composants, liste, parcours d'ajout, web app
├── js/
│   ├── main.js          démarrage
│   ├── api.js           appels au backend
│   ├── favoris.js       la liste des panneaux
│   ├── liste/           affichage de la liste, bouton Synchroniser
│   ├── ajout/           parcours d'ajout, étape par étape
│   └── ...              logo, message, statut, outils
├── icones/              icônes et écrans de démarrage
└── lib/                 SortableJS
```

## Lancer

La page passe par le backend : voir « Lancer en local » dans
[backend/README.md](../backend/README.md).
