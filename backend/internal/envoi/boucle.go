package envoi

import (
	"context"
	"time"
)

// Lancer la boucle jusqu'à l'arrêt du programme : un cycle toutes les 30 s,
// et tout de suite quand l'API le demande
func (s *Service) Lancer(ctx context.Context) {
	s.cycle(ctx)
	s.verifierBark(ctx)
	cycles := time.NewTicker(s.intervalle())
	defer cycles.Stop()
	pings := time.NewTicker(delaiPing)
	defer pings.Stop()
	for ctx.Err() == nil {
		s.attendre(ctx, cycles, pings)
	}
}

// attendre le prochain événement et y répondre
func (s *Service) attendre(ctx context.Context, cycles, pings *time.Ticker) {
	select {
	case <-ctx.Done():
	case l := <-s.listes:
		s.changerListe(l, "liste modifiée")
		s.cycle(ctx)
		cycles.Reset(s.intervalle())
	case <-s.forcer:
		s.toutRenvoyer("envoi demandé", true)
		s.cycle(ctx)
	case <-cycles.C:
		s.cycle(ctx)
	case <-pings.C:
		s.verifierBark(ctx)
	}
}
