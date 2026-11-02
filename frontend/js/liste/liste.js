// Affichage de la liste des panneaux ; on la réordonne en glissant ☰
import { $ } from "../dom.js";
import * as favoris from "../favoris.js";
import { carte } from "./carte.js";

export function initialiserListe() {
  favoris.abonner(dessiner);
  Sortable.create($("favoris"), {
    handle: ".poignee",
    animation: 150,
    ghostClass: "fantome",
    onEnd: (e) => {
      if (e.oldIndex !== e.newIndex) favoris.deplacer(e.oldIndex, e.newIndex);
    },
  });
}

function dessiner(liste) {
  $("favoris").replaceChildren(...liste.map(carte));
  $("vide").hidden = liste.length > 0;
  $("aide-ordre").hidden = liste.length < 2; // rien à réordonner avec un seul panneau
  $("synchroniser").hidden = liste.length === 0;
  $("compteur").textContent = `${liste.length} / ${favoris.MAX_FAVORIS}`;
}
