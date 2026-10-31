package envoi

import (
	"context"
	"time"

	"porte-cle/backend/internal/favoris"
)

// delaiRegroupement : une nouvelle liste n'est appliquée que 5 s après la
// dernière modification. Retirer 3 trajets d'affilée donne un seul envoi,
// avec la liste finale. Variable : les tests la raccourcissent.
var delaiRegroupement = 5 * time.Second

// minuteries de la boucle, et la liste qui attend la fin du regroupement
type minuteries struct {
	cycles, pings *time.Ticker
	regroupement  *time.Timer
	enAttente     favoris.Liste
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
	case m.enAttente = <-s.listes:
		m.regroupement.Reset(delaiRegroupement) // chaque modification relance l'attente
	case <-m.regroupement.C:
		s.changerListe(m.enAttente, "liste modifiée")
		s.cycle(ctx)
		m.cycles.Reset(s.intervalle())
	case <-s.forcer:
		s.toutRenvoyer("envoi demandé", true)
		s.cycle(ctx)
	case <-m.cycles.C:
		s.cycle(ctx)
	case <-m.pings.C:
		s.verifierBark(ctx)
	}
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
