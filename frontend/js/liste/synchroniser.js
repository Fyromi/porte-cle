// Bouton « Synchroniser » : renvoie tous les panneaux au porte-clé d'un coup,
// par exemple après son redémarrage.
// Le bouton lui-même suit l'envoi : grisé « Envoi en cours… », puis
// « Envoyé à 14:32 » pendant 5 s, puis il redevient normal.
import { $ } from "../dom.js";
import { appel, lire, PROBLEME } from "../api.js";
import { enNuit } from "../statut.js";

const DUREE_RESULTAT = 5000; // ms
// Vérifications successives de l'envoi (ms) : il part 5 s après le clic, ou
// jusqu'à 30 s plus tard si une place vient de servir
const ATTENTES = [7000, 15000, 30000];

let texteOrigine;

export function initialiserSynchro() {
  texteOrigine = $("synchroniser").textContent;
  $("synchroniser").addEventListener("click", synchroniser);
}

async function synchroniser() {
  afficher("Envoi en cours…", false);
  let resultat;
  try {
    const avant = await dernierEnvoi();
    await appel("POST", "/api/envoyer");
    resultat = await suivre(avant);
  } catch (e) {
    resultat = e.message;
  }
  afficher(resultat, true);
  setTimeout(() => afficher(texteOrigine, null), DUREE_RESULTAT);
}

// suivre : le texte du résultat, dès que le serveur a envoyé quelque chose de neuf
async function suivre(avant) {
  if (enNuit()) return "Envoi prévu à 6 h";
  for (const attente of ATTENTES) {
    await new Promise((fin) => setTimeout(fin, attente));
    const envoi = await dernierEnvoi().catch(() => avant);
    if (envoi && envoi !== avant) return `Envoyé à ${heureCourte(envoi)}`;
  }
  return PROBLEME;
}

// afficher un texte dans le bouton. resultat : false = en cours (grisé),
// true = résultat (inactif, pas grisé), null = bouton normal
function afficher(texte, resultat) {
  const bouton = $("synchroniser");
  bouton.textContent = texte;
  bouton.disabled = resultat !== null;
  bouton.classList.toggle("resultat", resultat === true);
}

// dernierEnvoi : heure du dernier envoi du serveur (texte ISO), ou null
const dernierEnvoi = async () => (await lire("/api/etat")).dernier_envoi;

const heureCourte = (iso) =>
  new Date(iso).toLocaleTimeString("fr-FR", { hour: "2-digit", minute: "2-digit", timeZone: "Europe/Paris" });
