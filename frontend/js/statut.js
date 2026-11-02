// La pastille en haut : tout va bien, nuit, ou problème. Rien de plus : le
// détail est pour l'administrateur (/api/etat).
import { $ } from "./dom.js";
import { lire } from "./api.js";

const TEXTES = {
  ok: "En fonctionnement",
  nuit: "Mode nuit",
  test: "Mode test",
  probleme: "Problème interne",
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

async function actualiser() {
  statut = await lire("/api/etat").then((e) => e.statut, () => "probleme");
  $("statut").textContent = TEXTES[statut] ?? TEXTES.probleme;
  $("statut").className = `pastille ${statut}`;
}
