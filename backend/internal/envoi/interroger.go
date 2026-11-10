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
		sv.actuels = idfm.Filtrer(passages, sv.favori.LigneRefs, sv.favori.DestinationRef, maintenant)
		sv.majA = maintenant
	}
}

// reponses : une requête par arrêt distinct ; un arrêt en erreur est absent
func (s *Service) reponses(ctx context.Context, maintenant time.Time) map[string][]idfm.Passage {
	reponses := map[string][]idfm.Passage{}
	for _, ref := range s.arrets() {
		passages, err := s.Source.Passages(ctx, ref)
		if err != nil {
			s.noterIDFM(maintenant, fmt.Errorf("arrêt %s : %w", ref, err))
			continue
		}
		reponses[ref] = passages
	}
	if len(reponses) == len(s.arrets()) {
		s.pannes.idfm.effacer()
		s.pannes.accesIDFM.effacer()
	}
	return reponses
}

// noterIDFM : panne chez IDFM, ou de notre accès (jeton, quota)
func (s *Service) noterIDFM(maintenant time.Time, err error) {
	log.Printf("IDFM, %v", err)
	if idfm.Indisponible(err) {
		s.pannes.idfm.noter(maintenant, err)
	} else {
		s.pannes.accesIDFM.noter(maintenant, err)
	}
}
