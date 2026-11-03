package envoi

import (
	"context"
	"time"
)

// cycle : interroger l'API, repérer ce qui a changé, envoyer
func (s *Service) cycle(ctx context.Context) {
	maintenant := s.horloge()
	defer s.publier(maintenant)

	if !s.listeLue {
		s.lireListe()
	}
	if EstLaNuit(maintenant) {
		s.aReprendre = "reprise après la nuit"
		return
	}
	if s.aReprendre != "" {
		s.toutRenvoyer(s.aReprendre, false)
		s.aReprendre = ""
	}
	s.interroger(ctx, maintenant)
	s.reperer(maintenant)
	s.controler(maintenant)
	s.envoyer(ctx, maintenant)
}

// reperer les favoris qui ont du nouveau (regles.go)
func (s *Service) reperer(maintenant time.Time) {
	for _, sv := range s.suivis {
		if sv.attente == "" {
			sv.attente = raison(sv.envoyes, sv.actuels, maintenant)
		}
	}
}

// controler : rien envoyé depuis 5 min → un favori, chacun son tour ;
// liste vide : le message 0/0 (vide.go)
func (s *Service) controler(maintenant time.Time) {
	if len(s.suivis) == 0 {
		s.controlerVide(maintenant)
		return
	}
	if maintenant.Sub(s.dernierEnvoi) < delaiControle {
		return
	}
	for _, sv := range s.suivis {
		if sv.attente != "" {
			return // un envoi part déjà
		}
	}
	s.prochainControle %= len(s.suivis)
	s.suivis[s.prochainControle].attente = "contrôle"
	s.prochainControle++
}
