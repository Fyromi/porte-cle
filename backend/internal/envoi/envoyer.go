package envoi

import (
	"context"
	"fmt"
	"log"
	"time"
)

// envoyer les favoris en attente, l'un après l'autre. Si bark-server échoue,
// les suivants attendent le cycle suivant.
func (s *Service) envoyer(ctx context.Context, cycle time.Time) {
	for i, sv := range s.suivis {
		if sv.pret(cycle) && !s.envoyerUn(ctx, i, cycle) {
			return
		}
	}
}

// envoyerUn : le favori i ; faux si bark-server a échoué (il reste en attente)
func (s *Service) envoyerUn(ctx context.Context, i int, cycle time.Time) bool {
	sv := s.suivis[i]
	texte, err := sv.pc3(i, len(s.suivis), s.horloge()).Texte()
	if err != nil {
		log.Printf("favori %d : %v", i+1, err) // impossible : la liste est validée
		sv.attente = ""
		return true
	}
	if err := s.Envoyeur.Envoyer(ctx, texte, fmt.Sprintf("horaires-%d", i+1)); err != nil {
		s.pannes.bark.noter(cycle, err)
		log.Printf("échec de l'envoi (%s), nouvel essai au prochain cycle : %v", sv.attente, err)
		return false
	}
	s.pannes.bark.effacer()
	log.Printf("%s (%s) : %s", s.verbe(), sv.attente, texte)
	sv.envoye(cycle, texte)
	s.dernierEnvoi = cycle
	return true
}

// verbe des journaux : en simulation, rien ne part vraiment
func (s *Service) verbe() string {
	if s.Simulation {
		return "simulé"
	}
	return "envoyé"
}
