// La liste des panneaux. Chaque modification est enregistrée aussitôt, et le
// serveur l'envoie au porte-clé. Refusée, la liste revient à la dernière
// enregistrée.
import { appel } from "./api.js";
import { annoncer } from "./message.js";
import { enNuit } from "./statut.js";

export const MAX_FAVORIS = 25; // la limite du porte-clé, comme côté serveur

let liste = [];
const abonnes = [];

// abonner : fn(liste) est appelée à chaque changement
export function abonner(fn) {
  abonnes.push(fn);
}

function prevenir() {
  abonnes.forEach((fn) => fn(liste));
}

export async function charger() {
  try {
    liste = (await appel("GET", "/api/favoris")).favoris;
  } catch (e) {
    annoncer(e.message, true);
  }
  prevenir();
}

async function enregistrer(nouvelle) {
  try {
    liste = (await appel("PUT", "/api/favoris", { favoris: nouvelle })).favoris;
    annoncer(enNuit() ? "Enregistré : le porte-clé sera mis à jour à 6 h." : "Porte-clé mis à jour.");
  } catch (e) {
    annoncer(e.message, true);
  }
  prevenir();
}

// meme : même ligne, même arrêt, même direction (le porte-clé les confondrait)
const meme = (a, b) => a.ligne === b.ligne && a.arret === b.arret && a.direction === b.direction;

export function ajouter(f) {
  if (liste.some((g) => meme(g, f))) return annoncer("Ce panneau est déjà dans la liste.", true);
  if (liste.length >= MAX_FAVORIS) return annoncer(`${MAX_FAVORIS} panneaux au plus.`, true);
  return enregistrer([...liste, f]);
}

export const retirer = (i) => enregistrer(liste.filter((_, j) => j !== i));

export function deplacer(depuis, vers) {
  const nouvelle = [...liste];
  nouvelle.splice(vers, 0, ...nouvelle.splice(depuis, 1));
  return enregistrer(nouvelle);
}
