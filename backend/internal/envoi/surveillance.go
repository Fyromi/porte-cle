package envoi

import (
	"context"
	"log"
)

// verifierBark : bark-server répond-il ?
func (s *Service) verifierBark(ctx context.Context) {
	if err := s.Envoyeur.Ping(ctx); err != nil {
		s.pannes.bark.noter(s.horloge(), err)
		log.Printf("bark-server ne répond pas : %v", err)
	} else {
		s.pannes.bark.effacer()
	}
	s.publier(s.horloge())
}
