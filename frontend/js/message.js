// Un message court en bas de l'écran : « Porte-clé mis à jour », erreurs
import { $ } from "./dom.js";

let minuterie;

export function annoncer(texte, erreur = false) {
  const zone = $("message");
  zone.textContent = texte;
  zone.classList.toggle("erreur", erreur);
  zone.hidden = false;
  clearTimeout(minuterie);
  minuterie = setTimeout(() => { zone.hidden = true; }, erreur ? 6000 : 3000);
}
