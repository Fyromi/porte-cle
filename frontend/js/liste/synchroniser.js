// Bouton « Synchroniser » : renvoie tous les panneaux au porte-clé d'un coup,
// par exemple après son redémarrage.
// À côté du bouton : « Envoi en cours… » puis « Envoyé à 14:32 ».
import { $ } from "../dom.js";
import { appel, lire, PROBLEME } from "../api.js";
import { enNuit } from "../statut.js";

// PAUSE : le bouton reste inactif 30 s après un clic, le temps que le
// porte-clé lise tout (des envois rapprochés se gêneraient sur l'iPhone)
const PAUSE = 30000;
// Vérifications successives de l'envoi (ms) : il part 5 s après le clic, ou
// jusqu'à 30 s plus tard si une place vient de servir
const ATTENTES = [7000, 15000, 30000];

export function initialiserSynchro() {
  $("synchroniser").addEventListener("click", synchroniser);
}

async function synchroniser() {
  const bouton = $("synchroniser");
  bouton.disabled = true;
  setTimeout(() => { bouton.disabled = false; }, PAUSE);
  try {
    const avant = await dernierEnvoi();
    await appel("POST", "/api/envoyer");
    await suivre(avant);
  } catch (e) {
    afficher(e.message);
  }
}

// suivre : « Envoyé à … » dès que le serveur a envoyé quelque chose de neuf
async function suivre(avant) {
  if (enNuit()) return afficher("Envoi prévu à 6 h.");
  afficher("Envoi en cours…");
  for (const attente of ATTENTES) {
    await new Promise((fin) => setTimeout(fin, attente));
    const envoi = await dernierEnvoi().catch(() => avant);
    if (envoi && envoi !== avant) return afficher(`Envoyé à ${heureCourte(envoi)}`);
  }
  afficher(PROBLEME);
}

// dernierEnvoi : heure du dernier envoi du serveur (texte ISO), ou null
const dernierEnvoi = async () => (await lire("/api/etat")).dernier_envoi;

const heureCourte = (iso) =>
  new Date(iso).toLocaleTimeString("fr-FR", { hour: "2-digit", minute: "2-digit", timeZone: "Europe/Paris" });

function afficher(texte) {
  $("synchro-suivi").textContent = texte;
}
