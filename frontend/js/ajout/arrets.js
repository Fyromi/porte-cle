// Les arrêts d'une ligne, avec une barre de recherche (le RER A en compte 46).
// L'arrêt choisi reste encadré : en revenant à la liste, on le retrouve.
import { el, sansAccents } from "../dom.js";
import { lire } from "../api.js";
import { zoneChargee, choixSimple, marquer } from "./zone.js";

export function etapeArrets(ligne, choisir) {
  const filtre = el("input", {
    type: "search", placeholder: "Filtrer (ex. Chatelet)",
    oninput: () => filtrer(liste, sansAccents(filtre.value)),
  });
  const liste = zoneChargee("liste-choix cadre", async () => {
    const arrets = await lire("/api/arrets", { ligne_refs: ligne.ligne_refs.join(",") });
    return arrets.map((a) => {
      const bouton = choixSimple(a.nom, a.ville, () => { marquer(liste, bouton); choisir(a); });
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
