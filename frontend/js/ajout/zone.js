// Outils communs aux étapes
import { el } from "../dom.js";

// zoneChargee : une zone qui affiche « Chargement… » puis ce que rend
// charger() (une liste d'éléments), ou le message d'erreur
export function zoneChargee(classe, charger) {
  const zone = el("div", { class: classe }, el("p", { class: "discret" }, "Chargement…"));
  charger().then(
    (enfants) => zone.replaceChildren(...enfants),
    (e) => zone.replaceChildren(el("p", { class: "erreur" }, e.message)));
  return zone;
}

// choixSimple : un bouton qui occupe toute la largeur
export function choixSimple(texte, detail, onclick) {
  return el("button", { type: "button", class: "choix", onclick },
    el("span", {}, texte), detail ? el("span", { class: "detail" }, detail) : null);
}

// marquer le bouton choisi parmi ceux du conteneur (encadré, aria-pressed)
export function marquer(conteneur, bouton) {
  if (!bouton) return;
  for (const b of conteneur.querySelectorAll("button")) b.setAttribute("aria-pressed", String(b === bouton));
}
