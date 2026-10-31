// Étape 4 : l'arrêt de départ, parmi ceux de la ligne, avec un filtre (le
// RER A en compte 46). Une fois l'arrêt choisi, le filtre ne montre plus que
// lui ; l'effacer permet d'en choisir un autre.
import { el, sansAccents } from "../dom.js";
import { lire } from "../api.js";
import { zoneChargee, choixSimple } from "./zone.js";

export function etapeArrets(ligne, choisir) {
  const filtre = el("input", {
    type: "search", placeholder: "Filtrer (ex. Chatelet)",
    oninput: () => filtrer(liste, sansAccents(filtre.value)),
  });
  const retenir = (a) => {
    filtre.value = a.nom;
    filtrer(liste, sansAccents(a.nom));
    choisir(a);
  };
  const liste = zoneChargee("liste-choix", async () => {
    const arrets = await lire("/api/arrets", { ligne_ref: ligne.ligne_ref });
    return arrets.map((a) => {
      const bouton = choixSimple(a.nom, a.ville, () => retenir(a));
      bouton.dataset.cherche = sansAccents(`${a.nom} ${a.ville}`);
      return bouton;
    });
  });
  return el("div", {}, filtre, liste);
}

function filtrer(liste, texte) {
  for (const bouton of liste.children) {
    bouton.hidden = !(bouton.dataset.cherche ?? "").includes(texte);
  }
}
