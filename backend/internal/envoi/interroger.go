package envoi

import (
	"context"
	"fmt"
	"log"
	"time"

	"porte-cle/backend/internal/idfm"
)

// interroger le temps réel et mettre à jour les passages de chaque favori.
// Arrêt en erreur : ses favoris gardent leurs dernières heures connues, sans
// les trains partis, sans rien inventer.
func (s *Service) interroger(ctx context.Context, maintenant time.Time) {
	reponses := s.reponses(ctx, maintenant)
	for _, sv := range s.suivis {
		passages, ok := reponses[sv.favori.ArretRef]
		if !ok {
			sv.actuels = aVenir(sv.actuels, maintenant)
			continue
		}
		sv.actuels = idfm.Filtrer(passages, sv.favori.LigneRef, sv.favori.DestinationRef, maintenant)
		sv.majA = maintenant
	}
}

// reponses : une requête par arrêt distinct ; un arrêt en erreur est absent
func (s *Service) reponses(ctx context.Context, maintenant time.Time) map[string][]idfm.Passage {
	reponses := map[string][]idfm.Passage{}
	for _, ref := range s.arrets() {
		passages, err := s.Source.Passages(ctx, ref)
		if err != nil {
			s.pannes.idfm.noter(maintenant, fmt.Errorf("arrêt %s : %w", ref, err))
			log.Printf("IDFM, arrêt %s : %v", ref, err)
			continue
		}
		reponses[ref] = passages
	}
	if len(reponses) == len(s.arrets()) {
		s.pannes.idfm.effacer()
	}
	return reponses
}
