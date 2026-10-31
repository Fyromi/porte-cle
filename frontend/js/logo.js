// Le logo d'une ligne, comme sur l'écran du porte-clé :
// "M1" → numéro dans un rond noir, "RER A" → lettre dans un cercle,
// le reste ("P", "T3a", "TER") → texte dans un rectangle
import { el } from "./dom.js";

export function logo(ligne) {
  if (/^M\d/.test(ligne)) return el("span", { class: "logo metro" }, ligne.slice(1));
  const rer = ligne.match(/^(?:RER )?([A-Z])$/);
  if (rer) return el("span", { class: "logo rer" }, rer[1]);
  return el("span", { class: "logo" }, ligne);
}
