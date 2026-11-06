// Bouton « Synchroniser » : renvoie tous les panneaux au porte-clé d'un coup,
// par exemple après son redémarrage.
// Le bouton lui-même suit l'envoi : grisé « Envoi… », puis « Envoyé à 14:32 »
// pendant 5 s, puis il redevient normal. En cas d'échec : « Échec »
// dans le bouton, le détail en message.
import { $ } from "../dom.js";
import { appel, lire, PROBLEME } from "../api.js";
import { annoncer } from "../message.js";
import { enNuit } from "../statut.js";

const DUREE_RESULTAT = 5000; // ms
// Vérifications successives de l'envoi (ms) : il part 5 s après le clic, ou
// jusqu'à 30 s plus tard si une place vient de servir
const ATTENTES = [7000, 15000, 30000];

let texteOrigine;

export function initialiserSynchro() {
  texteOrigine = texteBouton().textContent;
  $("synchroniser").addEventListener("click", synchroniser);
}

async function synchroniser() {
  afficher("Envoi…", false);
  let resultat;
  try {
    const avant = await dernierEnvoi();
    await appel("POST", "/api/envoyer");
    resultat = await suivre(avant);
  } catch (e) {
    annoncer(e.message, true);
    resultat = "Échec";
  }
  afficher(resultat, true);
  setTimeout(() => afficher(texteOrigine, null), DUREE_RESULTAT);
}

// suivre : le texte du résultat, dès que le serveur a envoyé quelque chose de
// neuf ; une erreur si rien n'est parti
async function suivre(avant) {
  if (enNuit()) return "Prévu à 6 h";
  for (const attente of ATTENTES) {
    await new Promise((fin) => setTimeout(fin, attente));
    const envoi = await dernierEnvoi().catch(() => avant);
    if (envoi && envoi !== avant) return `Envoyé à ${heureCourte(envoi)}`;
  }
  throw new Error(PROBLEME);
}

// afficher un texte dans le bouton (l'icône reste). resultat : false = en
// cours (grisé, icône qui tourne), true = résultat (inactif, pas grisé, sans
// icône), null = bouton normal
function afficher(texte, resultat) {
  const bouton = $("synchroniser");
  texteBouton().textContent = texte;
  bouton.disabled = resultat !== null;
  bouton.classList.toggle("en-cours", resultat === false);
  bouton.classList.toggle("resultat", resultat === true);
}

// dernierEnvoi : heure du dernier envoi du serveur (texte ISO), ou null
const dernierEnvoi = async () => (await lire("/api/etat")).dernier_envoi;

const heureCourte = (iso) =>
  new Date(iso).toLocaleTimeString("fr-FR", { hour: "2-digit", minute: "2-digit", timeZone: "Europe/Paris" });

const texteBouton = () => $("synchroniser").querySelector("span");
