// Bouton « Synchroniser » : renvoie tous les panneaux au porte-clé d'un coup,
// par exemple après son redémarrage.
import { $ } from "../dom.js";
import { appel } from "../api.js";
import { annoncer } from "../message.js";
import { enNuit } from "../statut.js";

// PAUSE : le bouton reste inactif 30 s après un clic, le temps que le
// porte-clé lise tout (des envois rapprochés se gêneraient sur l'iPhone)
const PAUSE = 30000;

export function initialiserSynchro() {
  $("synchroniser").addEventListener("click", synchroniser);
}

async function synchroniser() {
  const bouton = $("synchroniser");
  bouton.disabled = true;
  try {
    await appel("POST", "/api/envoyer");
    annoncer(enNuit()
      ? "Le porte-clé sera synchronisé à 6 h."
      : "Synchronisation lancée : le porte-clé reçoit tous ses panneaux dans quelques secondes.");
  } catch (e) {
    annoncer(e.message, true);
  }
  setTimeout(() => { bouton.disabled = false; }, PAUSE);
}
