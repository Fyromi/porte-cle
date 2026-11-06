// Le parcours d'ajout d'un panneau, en étapes empilées : Région, puis Type
// de ligne, Ligne, puis Arrêt et Direction dans un même bloc
// (arret-direction.js). Chaque étape apparaît sous la précédente une fois
// celle-ci choisie ; changer un choix efface les étapes suivantes. Toucher une
// direction ajoute le panneau.
import { $, el } from "../dom.js";
import { ajouter } from "../favoris.js";
import { etapeRegions, etapeTypes } from "./region.js";
import { etapeLignes } from "./lignes.js";
import { etapeArretDirection } from "./arret-direction.js";
import { marquer } from "./zone.js";

const choix = {};

const ETAPES = [
  { cle: "region", titre: "Région", contenu: (choisir) => etapeRegions(choisir) },
  { cle: "type", titre: "Type de ligne", contenu: (choisir) => etapeTypes(choix.region, choisir) },
  { cle: "ligne", titre: "Ligne", contenu: (choisir) => etapeLignes(choix, choisir) },
  // titre null : le bloc porte son propre titre (fil d'Ariane « Arrêt › Direction »)
  { cle: "arret", titre: null, contenu: () => etapeArretDirection(choix.ligne, ajouterPanneau) },
];

export function commencerAjout() {
  afficher(0);
}

// afficher l'étape i sous les précédentes ; les suivantes disparaissent
function afficher(i) {
  const blocs = $("etapes");
  while (blocs.children.length > i) blocs.lastElementChild.remove();
  ETAPES.slice(i).forEach((e) => delete choix[e.cle]);

  const etape = ETAPES[i];
  const bloc = el("div", { class: "etape" }, etape.titre ? el("h3", {}, etape.titre) : null);
  bloc.append(etape.contenu((valeur) => {
    choix[etape.cle] = valeur;
    afficher(i + 1);
  }));
  if (i < ETAPES.length - 1) bloc.addEventListener("click", (e) => marquer(bloc, e.target.closest("button")));
  blocs.append(bloc);
  if (i > 0) bloc.scrollIntoView({ behavior: "smooth", block: "nearest" }); // la voir apparaître
}

function ajouterPanneau(arret, d) {
  ajouter({
    ville: arret.ville,
    ligne: choix.ligne.ligne,
    arret: arret.arret,
    direction: d.direction,
    source: choix.region.id,
    couleur: choix.ligne.couleur,
    couleur_texte: choix.ligne.couleur_texte,
    arret_ref: arret.arret_ref,
    ligne_ref: choix.ligne.ligne_ref,
    destination_ref: d.destination_ref,
  });
}
