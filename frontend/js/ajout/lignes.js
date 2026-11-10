// Étape 3 : la ligne. Les bus sont trop nombreux (près de 2 000) : on
// cherche par numéro. Les TER, tous nommés « TER », s'affichent en liste :
// région et trajet.
import { el } from "../dom.js";
import { lire } from "../api.js";
import { zoneChargee, choixSimple } from "./zone.js";

export function etapeLignes(choix, choisir) {
  if (choix.type.recherche) return rechercheLignes(choix, choisir);
  if (choix.type.liste) return listeLignes(choix, choisir);
  return zoneChargee("lignes", async () => (await chercher(choix, "")).map((l) => boutonLigne(l, choisir)));
}

// listeLignes : une rangée par ligne, « Normandie … Dreux - Gare Montparnasse »
function listeLignes(choix, choisir) {
  return zoneChargee("liste-choix", async () => (await chercher(choix, ""))
    .map((l) => choixSimple(l.precision || l.ligne, l.trajet, () => choisir(l))));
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

// boutonLigne : aux couleurs de la ligne, avec sa précision s'il en faut
// une ("TER Grand-Est")
function boutonLigne(l, choisir) {
  const style = l.couleur ? `background:#${l.couleur};color:#${l.couleur_texte || "000"}` : null;
  return el("button", { type: "button", style, onclick: () => choisir(l) },
    l.ligne, l.precision ? el("small", {}, l.precision) : null);
}
