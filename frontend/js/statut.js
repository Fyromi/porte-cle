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

export function suivreStatut() {
  actualiser();
  setInterval(actualiser, 60000);
}

async function actualiser() {
  statut = await lire("/api/etat").then((e) => e.statut, () => "probleme");
  $("statut").textContent = TEXTES[statut] ?? TEXTES.probleme;
  $("statut").className = `pastille ${statut}`;
}
