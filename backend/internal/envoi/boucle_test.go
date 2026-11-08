package envoi

import (
	"context"
	"strings"
	"testing"
	"time"

	"porte-cle/backend/internal/favoris"
)

// Trois modifications d'affilée : un seul envoi, celui de la liste finale
func TestRegroupement(t *testing.T) {
	delaiRegroupement = 50 * time.Millisecond
	b := nouveauBanc(paris(8, 0))
	b.trains("SGL", 810)
	b.trains("Cergy", 815)
	arreter := lancerBoucle(b)
	time.Sleep(10 * time.Millisecond)      // démarrage : les 2 favoris partent
	b.regler(paris(8, 0).Add(time.Minute)) // places de nouveau libres
	for _, dest := range []string{"SGL", "Cergy", "SGL"} {
		b.service.NouvelleListe(favoris.Liste{Favoris: []favoris.Favori{favori(dest)}})
		time.Sleep(10 * time.Millisecond)
	}
	time.Sleep(200 * time.Millisecond)
	arreter()

	attendre(t, "démarrage puis liste finale", b.bark.recues, 3)
	if !strings.Contains(b.bark.recues[2], ";1/1;RER A|VdE|SGL|") {
		t.Errorf("liste finale : %q", b.bark.recues)
	}
}

// Trois clics sur Synchroniser : tous les favoris repartent tout de suite,
// une seule fois (les places viennent de servir : 10 s d'écart)
func TestSynchroniser(t *testing.T) {
	delaiRegroupement = 50 * time.Millisecond
	b := nouveauBanc(paris(8, 0))
	b.trains("SGL", 810)
	b.trains("Cergy", 815)
	arreter := lancerBoucle(b)
	time.Sleep(10 * time.Millisecond)      // démarrage : les 2 favoris partent
	b.regler(paris(8, 0).Add(time.Minute)) // places de nouveau libres
	for range 3 {
		b.service.ToutEnvoyer()
		time.Sleep(10 * time.Millisecond)
	}
	time.Sleep(200 * time.Millisecond)
	arreter()

	attendre(t, "démarrage puis synchronisation", b.bark.recues, 4)
	if !strings.Contains(b.bark.recues[3], ";2/2;RER A|VdE|Cergy|") {
		t.Errorf("synchronisation : %q", b.bark.recues)
	}
}

// lancerBoucle : la vraie boucle en fond ; la fonction rendue l'arrête et
// attend sa fin (les notifications reçues se lisent ensuite sans concurrence)
func lancerBoucle(b *banc) func() {
	ctx, arreter := context.WithCancel(context.Background())
	fini := make(chan struct{})
	go func() { b.service.Lancer(ctx); close(fini) }()
	return func() { arreter(); <-fini }
}
