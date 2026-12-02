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

// reponses : une requête par arrêt distinct ; un arrêt en erreur est absent.
// Une sorte de panne (IDFM, notre accès) que ce cycle n'a pas vue est finie :
// une erreur isolée ne reste pas affichée tant qu'une autre sorte dure.
func (s *Service) reponses(ctx context.Context, maintenant time.Time) map[string][]idfm.Passage {
	reponses := map[string][]idfm.Passage{}
	vues := map[*panne]bool{}
	for _, ref := range s.arrets() {
		passages, err := s.Source.Passages(ctx, ref)
		if err != nil {
			vues[s.noterIDFM(maintenant, fmt.Errorf("arrêt %s : %w", ref, err))] = true
			continue
		}
		reponses[ref] = passages
	}
	for _, p := range []*panne{&s.pannes.idfm, &s.pannes.accesIDFM} {
		if !vues[p] {
			p.effacer()
		}
	}
	return reponses
}

// noterIDFM : panne chez IDFM, ou de notre accès (jeton, quota) ; rend la
// panne notée
func (s *Service) noterIDFM(maintenant time.Time, err error) *panne {
	log.Printf("IDFM, %v", err)
	p := &s.pannes.accesIDFM
	if idfm.Indisponible(err) {
		p = &s.pannes.idfm
	}
	p.noter(maintenant, err)
	return p
}
