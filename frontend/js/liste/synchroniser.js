// Synchroniser : renvoie tous les panneaux au porte-clé d'un coup, par exemple
// après son redémarrage. Le bouton suit l'envoi (bouton-synchro.js) :
// « Envoi… », puis « Envoyé à 14:32 » pendant 5 s, ou « Échec » avec le
// détail en message.
import { appel, lire, PROBLEME } from "../api.js";
import { annoncer } from "../message.js";
import { enNuit } from "../statut.js";
import { surClic, montrerEnvoi, montrerResultat, retablir } from "./bouton-synchro.js";

const DUREE_RESULTAT = 5000; // ms : le temps de lire « Envoyé à HH:MM »
// L'envoi est vérifié chaque seconde, 45 s au plus : il part en 1 à 2 s, ou
// jusqu'à 10 s plus tard si une place vient de servir
const INTERVALLE = 1000; // ms : l'envoi part en 1 à 2 s, chaque seconde suffit
const DUREE_MAX = 45000; // ms : même délai max que l'appel à bark-server

export function initialiserSynchro() {
  surClic(synchroniser);
}

async function synchroniser() {
  montrerEnvoi();
  let resultat;
  try {
    const avant = await dernierEnvoi();
    await appel("POST", "/api/envoyer");
    resultat = await suivre(avant);
  } catch (e) {
    annoncer(e.message, true);
    resultat = "Échec";
  }
  montrerResultat(resultat);
  setTimeout(retablir, DUREE_RESULTAT);
}

// suivre : le texte du résultat, dès que le serveur a envoyé quelque chose de
// neuf ; une erreur si rien n'est parti
async function suivre(avant) {
  if (enNuit()) return "Prévu à 6 h";
  for (let t = 0; t < DUREE_MAX; t += INTERVALLE) {
    await new Promise((fin) => setTimeout(fin, INTERVALLE));
    const envoi = await dernierEnvoi().catch(() => avant);
    if (envoi && envoi !== avant) return `Envoyé à ${heureCourte(envoi)}`;
  }
  throw new Error(PROBLEME);
}

// dernierEnvoi : heure du dernier envoi du serveur (texte ISO), ou null
const dernierEnvoi = async () => (await lire("/api/etat")).dernier_envoi;

const heureCourte = (iso) =>
  new Date(iso).toLocaleTimeString("fr-FR", { hour: "2-digit", minute: "2-digit", timeZone: "Europe/Paris" });
