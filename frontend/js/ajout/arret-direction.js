// Étape 4 : l'arrêt puis la direction, dans un même bloc. Choisir un arrêt
// remplace la liste des arrêts (et sa barre de recherche) par celle de ses
// directions ; le titre devient le fil d'Ariane « Arrêt › Direction », et
// toucher « Arrêt » y revient, liste et filtre tels qu'on les avait laissés.
// Les deux vues partagent un cadre de hauteur fixe dans lequel elles
// défilent : la page garde sa hauteur et ne saute pas. Chaque passage se fait
// en fondu léger.
import { el, apparaitre } from "../dom.js";
import { etapeArrets } from "./arrets.js";
import { etapeDirections } from "./directions.js";

export function etapeArretDirection(ligne, ajouter) {
  const vue = { titre: el("h3", { class: "fil" }), directions: el("div", { hidden: true }) };
  vue.arrets = etapeArrets(ligne, (arret) => montrerDirections(vue, ligne, arret, ajouter));
  vue.cadre = el("div", { class: "cadre" }, vue.arrets, vue.directions);
  montrerArrets(vue);
  return el("div", {}, vue.titre, vue.cadre);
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
  vue.positionArrets = vue.cadre.scrollTop; // pour retrouver la liste au retour
  vue.arrets.hidden = true;
  vue.directions.hidden = false;
  vue.cadre.scrollTop = 0;
  apparaitre(vue.titre);
  apparaitre(vue.directions);
}

// revenirAuxArrets : depuis le fil d'Ariane, en fondu
function revenirAuxArrets(vue) {
  montrerArrets(vue);
  vue.cadre.scrollTop = vue.positionArrets;
  apparaitre(vue.titre);
  apparaitre(vue.arrets);
}
