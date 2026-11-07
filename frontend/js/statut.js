// Le panneau d'information en haut de la page : rien quand tout va bien, un
// texte simple sinon (nuit, panne d'IDFM, souci de notre côté). Le détail est
// pour l'administrateur (/api/etat, journaux).
import { $ } from "./dom.js";
import { lire } from "./api.js";

// statut du backend → [genre du panneau, texte]
const PANNEAUX = {
  nuit: ["info", "En pause jusqu'à 6 h : le porte-clé dort."],
  panne_idfm: ["alerte", "Panne des services Île-de-France Mobilités : le porte-clé garde les derniers horaires reçus."],
  panne_interne: ["alerte", "Oups, un souci de mon côté… Écris\u2011moi !"], // trait d'union insécable
};

let statut = "ok";

// enNuit : le porte-clé dort, il sera mis à jour à 6 h
export const enNuit = () => statut === "nuit";

// suivreStatut : toutes les 20 s, et dès que l'on revient sur l'onglet
export function suivreStatut() {
  actualiser();
  setInterval(actualiser, 20000);
  document.addEventListener("visibilitychange", () => {
    if (!document.hidden) actualiser();
  });
}

// actualiser : serveur injoignable = souci de notre côté ; statut inconnu
// (autre que « ok ») aussi
async function actualiser() {
  statut = await lire("/api/etat").then((e) => e.statut, () => "panne_interne");
  const panneau = statut === "ok" ? null : (PANNEAUX[statut] ?? PANNEAUX.panne_interne);
  const bandeau = $("bandeau");
  bandeau.hidden = !panneau;
  if (panneau) {
    bandeau.className = `bandeau ${panneau[0]}`;
    bandeau.textContent = panneau[1];
  }
}
