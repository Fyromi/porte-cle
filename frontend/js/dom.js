// Petits outils pour fabriquer la page

export const $ = (id) => document.getElementById(id);

// el("div", {class: "x", onclick: f}, enfant…) : le texte passe par
// textContent, jamais par innerHTML (les noms viennent des API)
export function el(balise, attributs = {}, ...enfants) {
  const e = document.createElement(balise);
  for (const [nom, valeur] of Object.entries(attributs)) {
    if (nom.startsWith("on")) e.addEventListener(nom.slice(2), valeur);
    else if (valeur === true) e.setAttribute(nom, "");
    else if (valeur !== false && valeur != null) e.setAttribute(nom, valeur);
  }
  for (const enfant of enfants.flat()) {
    if (enfant != null) e.append(enfant);
  }
  return e;
}

// sansAccents : pour comparer "chatelet" et "Châtelet"
export const sansAccents = (s) => s.normalize("NFD").replace(/[̀-ͯ]/g, "").toLowerCase();

// apparaitre : fondu léger (0,2 s) d'un élément qui vient d'être montré, sauf
// si l'iPhone demande de réduire les animations (réglages d'accessibilité)
export function apparaitre(e) {
  if (matchMedia("(prefers-reduced-motion: reduce)").matches) return;
  e.animate([{ opacity: 0 }, { opacity: 1 }], { duration: 200, easing: "ease-out" });
}
