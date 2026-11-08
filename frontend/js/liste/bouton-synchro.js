// Le bouton « Synchroniser » à l'écran. Il garde sa taille. Pendant l'envoi,
// l'icône tourne à sa place et « Envoi… » part du « S » de « Synchroniser » ;
// le résultat (« Envoyé à 18:10 », « Prévu à 6 h », « Échec ») prend tout le
// bouton, centré, sans icône.
import { $ } from "../dom.js";

const bouton = () => $("synchroniser");
const texte = () => bouton().querySelector("span");
let texteOrigine;

// surClic : action lancée par le bouton
export function surClic(action) {
  texteOrigine = texte().textContent;
  bouton().addEventListener("click", action);
}

// montrerEnvoi : grisé, icône qui tourne, « Envoi… »
export function montrerEnvoi() {
  figer();
  afficher("Envoi…", "en-cours");
}

// montrerResultat : inactif mais pas grisé, centré, sans icône
export const montrerResultat = (t) => afficher(t, "resultat");

// retablir : le bouton normal
export const retablir = () => afficher(texteOrigine, null);

function afficher(t, etat) {
  texte().textContent = t;
  bouton().disabled = etat !== null;
  bouton().classList.toggle("en-cours", etat === "en-cours");
  bouton().classList.toggle("resultat", etat === "resultat");
}

// figer la taille du bouton et celle de son texte telles qu'avec
// « Synchroniser », au premier envoi (caché au chargement, le bouton n'a pas
// encore de taille). --largeur-texte : le CSS l'ignore pour le résultat.
function figer() {
  if (bouton().style.width) return;
  bouton().style.setProperty("--largeur-texte", `${texte().scrollWidth}px`);
  bouton().style.width = `${bouton().offsetWidth}px`;
}
