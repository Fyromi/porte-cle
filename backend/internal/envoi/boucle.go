package envoi

import (
	"context"
	"time"

	"porte-cle/backend/internal/favoris"
)

// delaiRegroupement : une nouvelle liste (ou une synchronisation demandée)
// n'est appliquée que 5 s après la dernière demande. Retirer 3 panneaux
// d'affilée donne un seul envoi, avec la liste finale. Variable : les tests la raccourcissent.
var delaiRegroupement = 5 * time.Second

// minuteries de la boucle, et les demandes qui attendent la fin du regroupement
type minuteries struct {
	cycles, pings *time.Ticker
	regroupement  *time.Timer
	liste         *favoris.Liste // nouvelle liste, nil si aucune
	synchroniser  bool           // tout renvoyer (bouton Synchroniser)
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
		m.synchroniser = true
		m.regroupement.Reset(delaiRegroupement)
	case <-m.regroupement.C:
		s.appliquer(ctx, m)
	case <-m.cycles.C:
		s.cycle(ctx)
	case <-m.pings.C:
		s.verifierBark(ctx)
	}
}

// appliquer les demandes regroupées puis envoyer. Une nouvelle liste renvoie
// déjà tous les panneaux : la synchronisation n'ajoute rien dans ce cas.
func (s *Service) appliquer(ctx context.Context, m *minuteries) {
	if m.liste != nil {
		s.changerListe(*m.liste, "liste modifiée")
	} else if m.synchroniser {
		s.toutRenvoyer("synchronisation demandée", true)
	}
	m.liste, m.synchroniser = nil, false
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
