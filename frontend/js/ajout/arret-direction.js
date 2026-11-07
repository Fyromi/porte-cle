// Étape 4 : l'arrêt puis la direction, dans un même bloc. Choisir un arrêt
// remplace la liste des arrêts (et sa barre de recherche) par celle de ses
// directions ; le titre devient le fil d'Ariane « Arrêt › Direction », et
// toucher « Arrêt » y revient, liste et filtre tels qu'on les avait laissés.
// Chaque liste défile dans un cadre de hauteur fixe (ajout.css) : le bloc
// garde la même hauteur d'une vue à l'autre, et la page ne saute pas. Chaque
// passage se fait en fondu léger.
import { el, apparaitre } from "../dom.js";
import { etapeArrets } from "./arrets.js";
import { etapeDirections } from "./directions.js";

export function etapeArretDirection(ligne, ajouter) {
  const vue = { titre: el("h3", { class: "fil" }), directions: el("div", { hidden: true }) };
  vue.arrets = etapeArrets(ligne, (arret) => montrerDirections(vue, ligne, arret, ajouter));
  montrerArrets(vue);
  return el("div", {}, vue.titre, vue.arrets, vue.directions);
}

// montrerArrets : titre « Arrêt », barre de recherche et liste des arrêts
function montrerArrets(vue) {
  vue.titre.replaceChildren("Arrêt");
  vue.arrets.hidden = false;
  vue.directions.hidden = true;
}

// montrerDirections : fil « Arrêt › Direction », directions de l'arrêt choisi
function montrerDirections(vue, ligne, arret, ajouter) {
  const retour = el("button", { type: "button", onclick: () => revenirAuxArrets(vue) }, "Arrêt");
  vue.titre.replaceChildren(retour, " › Direction");
  vue.directions.replaceChildren(etapeDirections(ligne, arret, (d) => ajouter(arret, d)));
  vue.positionArrets = cadreArrets(vue).scrollTop; // une liste cachée l'oublie
  vue.arrets.hidden = true;
  vue.directions.hidden = false;
  apparaitre(vue.titre);
  apparaitre(vue.directions);
}

// revenirAuxArrets : depuis le fil d'Ariane, en fondu
function revenirAuxArrets(vue) {
  montrerArrets(vue);
  cadreArrets(vue).scrollTop = vue.positionArrets;
  apparaitre(vue.titre);
  apparaitre(vue.arrets);
}

const cadreArrets = (vue) => vue.arrets.querySelector(".cadre");
