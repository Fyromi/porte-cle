// Le bouton « Synchroniser » à l'écran. Seul son texte change : le bouton
// garde sa taille, l'icône sa place, et chaque texte part du « S » de
// « Synchroniser ». Les autres textes (« Envoi… », « Envoyé 18:10 »,
// « Prévu à 6 h », « Échec ») sont choisis pour tenir dans sa largeur.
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

// montrerResultat : inactif mais pas grisé, sans icône (sa place reste)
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
// encore de taille). Un texte un peu plus long mord sur la marge intérieure.
function figer() {
  if (bouton().style.width) return;
  texte().style.width = `${texte().scrollWidth}px`;
  bouton().style.width = `${bouton().offsetWidth}px`;
}
