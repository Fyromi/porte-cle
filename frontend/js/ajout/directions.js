// Étape 5 : la direction. Ce sont les terminus annoncés en ce moment pour
// cette ligne à cet arrêt ; toucher l'un d'eux ajoute le panneau.
import { el } from "../dom.js";
import { lire } from "../api.js";
import { zoneChargee, choixSimple } from "./zone.js";

const AUCUNE = "Aucun train annoncé en ce moment à cet arrêt. "
  + "La nuit, réessayez dans la journée.";

export function etapeDirections(choix, ajouter) {
  return zoneChargee("liste-choix", async () => {
    const directions = await lire("/api/directions", {
      arret_ref: choix.arret.arret_ref,
      ligne_ref: choix.ligne.ligne_ref,
    });
    if (!directions.length) return [el("p", { class: "discret" }, AUCUNE)];
    return [
      el("p", { class: "discret" }, "Directions des trains annoncés pour les prochaines heures : si l'une manque, réessayez plus tard."),
      ...directions.map((d) => choixSimple(`→ ${d.nom}`, "Ajouter", () => ajouter(d))),
    ];
  });
}
