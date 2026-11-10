// Les directions d'une ligne à un arrêt : les terminus annoncés en ce moment
// par le temps réel ; toucher l'un d'eux ajoute le panneau.
import { el } from "../dom.js";
import { lire } from "../api.js";
import { zoneChargee, choixSimple } from "./zone.js";

const AUCUNE = "Aucun train annoncé en ce moment à cet arrêt.";

export function etapeDirections(ligne, arret, ajouter) {
  return zoneChargee("liste-choix cadre sans-recherche", async () => {
    const directions = await lire("/api/directions", {
      arret_ref: arret.arret_ref,
      ligne_refs: ligne.ligne_refs.join(","),
    });
    if (!directions.length) return [el("p", { class: "discret" }, AUCUNE)];
    return directions.map((d) => choixSimple(`→ ${d.nom}`, null, () => ajouter(d)));
  });
}
