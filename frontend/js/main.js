// Mon porte-clé : choisir les panneaux affichés par le porte-clé.
// Sans framework ni compilation : des modules JavaScript, un par rôle.
import { empecherZoom } from "./app.js";
import { suivreStatut } from "./statut.js";
import { charger } from "./favoris.js";
import { initialiserListe } from "./liste/liste.js";
import { initialiserSynchro } from "./liste/synchroniser.js";
import { commencerAjout } from "./ajout/parcours.js";

empecherZoom();
initialiserListe();
initialiserSynchro();
suivreStatut();
charger();
commencerAjout();
