package envoi

import (
	"strings"
	"testing"

	"porte-cle/backend/internal/favoris"
)

func TestNouvelleListe(t *testing.T) {
	b := nouveauBanc(paris(8, 0))
	b.trains("SGL", 810)
	b.trains("Cergy", 815)
	b.cycle(8, 0)

	// Réordonnée : chaque favori change de place et repart aussitôt, même
	// envoyé il y a moins d'une minute
	b.service.changerListe(favoris.Liste{Favoris: []favoris.Favori{favori("Cergy"), favori("SGL")}}, "liste modifiée")
	recues := b.cycle(8, 0)
	attendre(t, "liste réordonnée", recues, 2)
	if !strings.HasPrefix(recues[0], "horaires-1 PC3;08:00:00;1/2;RER A|VdE|Cergy|") {
		t.Errorf("liste réordonnée : %q", recues)
	}
}
