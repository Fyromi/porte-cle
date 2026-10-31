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

// ToutEnvoyer : envoi immédiat de tous les favoris (test)
func (s *Service) ToutEnvoyer() {
	select {
	case s.forcer <- struct{}{}:
	default: // déjà demandé
	}
}
