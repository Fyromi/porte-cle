// Étape 4 : l'arrêt, parmi ceux de la ligne, avec un filtre (le RER A en
// compte 46). L'arrêt choisi reste encadré dans la liste entière : on en
// choisit un autre d'un simple toucher.
import { el, sansAccents } from "../dom.js";
import { lire } from "../api.js";
import { zoneChargee, choixSimple } from "./zone.js";

export function etapeArrets(ligne, choisir) {
  const filtre = el("input", {
    type: "search", placeholder: "Filtrer (ex. Chatelet)",
    oninput: () => filtrer(liste, sansAccents(filtre.value)),
  });
  const liste = zoneChargee("liste-choix", async () => {
    const arrets = await lire("/api/arrets", { ligne_ref: ligne.ligne_ref });
    return arrets.map((a) => {
      const bouton = choixSimple(a.nom, a.ville, () => choisir(a));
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
