// Mon porte-clé : choisir les trajets affichés par le porte-clé.
// Sans framework ni compilation : des modules JavaScript, un par rôle.
import { suivreStatut } from "./statut.js";
import { charger } from "./favoris.js";
import { initialiserListe } from "./liste/liste.js";
import { commencerAjout } from "./ajout/parcours.js";

initialiserListe();
suivreStatut();
charger();
commencerAjout();
