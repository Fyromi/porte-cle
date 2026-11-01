package envoi

import "porte-cle/backend/internal/favoris"

// NouvelleListe : la liste vient d'être enregistrée ; tous les favoris
// partent 5 s après la dernière modification (boucle.go). Ne bloque
// pas : seule la dernière liste compte.
func (s *Service) NouvelleListe(l favoris.Liste) {
	select {
	case <-s.listes: // une liste pas encore prise en compte : remplacée
	default:
	}
	s.listes <- l
}

// ToutEnvoyer : renvoyer tous les favoris (bouton Synchroniser de la page,
// après un redémarrage du porte-clé), 5 s après la dernière demande comme une
// nouvelle liste (boucle.go). Ne bloque pas.
func (s *Service) ToutEnvoyer() {
	select {
	case s.forcer <- struct{}{}:
	default: // déjà demandé
	}
}
