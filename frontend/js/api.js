// Appels au backend. Le message d'une saisie refusée (400) s'affiche tel
// quel ; toute autre erreur devient « Problème interne » : la personne qui
// utilise la page n'a pas à connaître la mécanique derrière.

export const PROBLEME = "Problème interne : réessayez dans quelques minutes.";

export class SaisieRefusee extends Error {}

export async function appel(methode, chemin, corps) {
  const options = { method: methode };
  if (corps !== undefined) {
    options.headers = { "Content-Type": "application/json" };
    options.body = JSON.stringify(corps);
  }
  const rep = await fetch(chemin, options).catch(() => null);
  const donnees = await rep?.json().catch(() => ({}));
  if (rep?.status === 400) throw new SaisieRefusee(donnees.erreur);
  if (!rep?.ok) throw new Error(PROBLEME);
  return donnees;
}

// lire("/api/lignes", {onglet: "rer"})
export const lire = (chemin, params = {}) => appel("GET", `${chemin}?${new URLSearchParams(params)}`);
