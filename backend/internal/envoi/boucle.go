package envoi

import (
	"context"
	"time"

	"porte-cle/backend/internal/favoris"
)

// delaiRegroupement : une nouvelle liste n'est appliquée que 3,5 s après la
// dernière modification (chaque modification relance l'attente) : des
// modifications rapprochées donnent un seul envoi, avec la liste finale.
// Variable : les tests la raccourcissent.
var delaiRegroupement = 3500 * time.Millisecond

// minuteries de la boucle, et la liste qui attend la fin du regroupement
type minuteries struct {
	cycles, pings *time.Ticker
	regroupement  *time.Timer
	liste         *favoris.Liste // nouvelle liste, nil si aucune
}

// Lancer la boucle jusqu'à l'arrêt du programme : un cycle toutes les 30 s,
// et quand l'API le demande
func (s *Service) Lancer(ctx context.Context) {
	s.cycle(ctx)
	s.verifierBark(ctx)
	m := nouvellesMinuteries(s.intervalle())
	defer m.arreter()
	for ctx.Err() == nil {
		s.attendre(ctx, m)
	}
}

// attendre le prochain événement et y répondre
func (s *Service) attendre(ctx context.Context, m *minuteries) {
	select {
	case <-ctx.Done():
	case l := <-s.listes:
		m.liste = &l
		m.regroupement.Reset(delaiRegroupement) // chaque demande relance l'attente
	case <-s.forcer:
		s.synchroniser(ctx, m)
	case <-m.regroupement.C:
		s.appliquerListe(ctx, m)
	case <-m.cycles.C:
		s.cycle(ctx)
	case <-m.pings.C:
		s.verifierBark(ctx)
	}
}

// appliquerListe : la nouvelle liste, à la fin du regroupement ; tous les
// panneaux repartent
func (s *Service) appliquerListe(ctx context.Context, m *minuteries) {
	s.changerListe(*m.liste, "liste modifiée")
	m.liste = nil
	s.relancer(ctx, m)
}

// synchroniser : tout renvoyer, tout de suite , en gardant les 30 s par place. Si une nouvelle liste attend, elle renverra tout
// elle-même à la fin du regroupement.
func (s *Service) synchroniser(ctx context.Context, m *minuteries) {
	if m.liste != nil {
		return
	}
	s.toutRenvoyer("synchronisation demandée", true)
	s.relancer(ctx, m)
}

// relancer : un cycle maintenant, le suivant un intervalle plus tard
func (s *Service) relancer(ctx context.Context, m *minuteries) {
	s.cycle(ctx)
	m.cycles.Reset(s.intervalle())
}

func nouvellesMinuteries(intervalle time.Duration) *minuteries {
	m := &minuteries{
		cycles:       time.NewTicker(intervalle),
		pings:        time.NewTicker(delaiPing),
		regroupement: time.NewTimer(delaiRegroupement),
	}
	m.regroupement.Stop() // ne part qu'après une modification de la liste
	return m
}

func (m *minuteries) arreter() {
	m.cycles.Stop()
	m.pings.Stop()
	m.regroupement.Stop()
}
