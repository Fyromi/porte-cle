// Étape 3 : la ligne. Les bus sont trop nombreux (près de 2 000) : on
// cherche par numéro. Une ligne peut regrouper plusieurs lignes IDFM
// (ligne_refs : les TER d'une région).
import { el } from "../dom.js";
import { lire } from "../api.js";
import { zoneChargee } from "./zone.js";

export function etapeLignes(choix, choisir) {
  if (choix.type.recherche) return rechercheLignes(choix, choisir);
  return zoneChargee("lignes", async () => (await chercher(choix, "")).map((l) => boutonLigne(l, choisir)));
}

function chercher(choix, q) {
  return lire("/api/lignes", { reseau: choix.region.id, onglet: choix.type.id, q });
}

// rechercheLignes : un champ "numéro", les lignes trouvées en dessous
function rechercheLignes(choix, choisir) {
  const resultats = el("div", { class: "lignes" });
  let minuterie;
  const champ = el("input", {
    type: "search", inputmode: "numeric", placeholder: "Numéro du bus (ex. 21)",
    oninput: () => {
      clearTimeout(minuterie);
      minuterie = setTimeout(() => afficherTrouvees(resultats, choix, champ.value.trim(), choisir), 300);
    },
  });
  return el("div", {}, champ, resultats);
}

async function afficherTrouvees(resultats, choix, q, choisir) {
  if (!q) return resultats.replaceChildren();
  const trouvees = await chercher(choix, q).catch(() => []);
  resultats.replaceChildren(...trouvees.map((l) => boutonLigne(l, choisir)));
  if (!trouvees.length) resultats.append(el("p", { class: "discret" }, "Aucune ligne trouvée."));
}

// boutonLigne : aux couleurs de la ligne ; sa précision quand il y en a une
// (onglet TER : la région, « Normandie »), sinon son nom (« M1 », « RER B »)
function boutonLigne(l, choisir) {
  const style = l.couleur ? `background:#${l.couleur};color:#${l.couleur_texte || "000"}` : null;
  return el("button", { type: "button", style, onclick: () => choisir(l) }, l.precision || l.ligne);
}
