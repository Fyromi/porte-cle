// Le logo d'une ligne, de la même forme que sur l'écran du porte-clé :
// "M1" → numéro dans un rond, "RER A" → lettre dans un cercle, le reste
// ("P", "T3a", "TER") → texte dans un rectangle. Aux couleurs de la ligne
// quand on les connaît.
import { el } from "./dom.js";

export function logo(f) {
  const style = f.couleur ? `--ligne:#${f.couleur};--ligne-texte:#${f.couleur_texte || "000"}` : null;
  const [forme, texte] = formeEtTexte(f.ligne);
  return el("span", { class: `logo ${forme}`, style }, texte);
}

function formeEtTexte(ligne) {
  if (/^M\d/.test(ligne)) return ["metro", ligne.slice(1)];
  const rer = ligne.match(/^(?:RER )?([A-Z])$/);
  if (rer) return ["rer", rer[1]];
  return ["", ligne];
}
