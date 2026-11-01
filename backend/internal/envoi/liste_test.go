package envoi

import (
	"strings"
	"testing"
	"time"

	"porte-cle/backend/internal/favoris"
)

// Réordonnée : chaque favori change de place et repart, sans attendre la
// minute d'écart, mais pas moins de 30 s après le dernier message sur
// sa nouvelle place (même id Bark)
func TestNouvelleListe(t *testing.T) {
	b := nouveauBanc(paris(8, 0))
	b.trains("SGL", 810)
	b.trains("Cergy", 815)
	b.cycle(8, 0)

	b.service.changerListe(favoris.Liste{Favoris: []favoris.Favori{favori("Cergy"), favori("SGL")}}, "liste modifiée")
	attendre(t, "10 s après", b.cycleLe(paris(8, 0).Add(10*time.Second)), 0)
	recues := b.cycleLe(paris(8, 0).Add(30 * time.Second))
	attendre(t, "30 s après", recues, 2)
	if !strings.HasPrefix(recues[0], "horaires-1 PC3;08:00:30;1/2;RER A|VdE|Cergy|") {
		t.Errorf("liste réordonnée : %q", recues)
	}
}
