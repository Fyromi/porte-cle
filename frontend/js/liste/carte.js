// Un panneau de la liste : logo, direction, arrêt, et le bouton retirer
import { el } from "../dom.js";
import { logo } from "../logo.js";
import { retirer } from "../favoris.js";

export function carte(f, i) {
  return el("li", { class: "favori" },
    el("span", { class: "poignee", "aria-hidden": "true" }, "☰"),
    logo(f),
    el("div", { class: "infos" },
      el("div", { class: "direction" }, f.direction),
      el("div", { class: "arret" }, f.arret)),
    el("button", { class: "retirer", type: "button", "aria-label": "Retirer", title: "Retirer", onclick: () => confirmerRetrait(f, i) }));
}

function confirmerRetrait(f, i) {
  if (confirm(`Retirer le panneau « ${f.arret} → ${f.direction} » ?`)) retirer(i);
}
