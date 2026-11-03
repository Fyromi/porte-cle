package envoi

import (
	"errors"
	"testing"

	"porte-cle/backend/internal/favoris"
)

const vide0800 = "horaires-0 PC3;08:00:00;0/0"

func TestListeVidee(t *testing.T) {
	b := nouveauBanc(paris(8, 0))
	b.cycle(8, 0)
	b.service.changerListe(favoris.Liste{}, "liste modifiée")
	if recues := b.cycle(8, 0); len(recues) != 1 || recues[0] != vide0800 {
		t.Fatalf("liste vidée : %q", recues)
	}
	attendre(t, "08:04", b.cycle(8, 4), 0)
	attendre(t, "contrôle de 08:05", b.cycle(8, 5), 1)
}

func TestDemarrageVide(t *testing.T) {
	b := nouveauBancAvec(paris(8, 0), fauxFichier{})
	if recues := b.cycle(8, 0); len(recues) != 1 || recues[0] != vide0800 {
		t.Errorf("démarrage, liste vide : %q", recues)
	}
}

// NAS injoignable : la liste est inconnue, pas vide ; le porte-clé garde la sienne
func TestNASInjoignable(t *testing.T) {
	b := nouveauBancAvec(paris(8, 0), fauxFichier{err: errors.New("NAS")})
	attendre(t, "démarrage", b.cycle(8, 0), 0)
	attendre(t, "contrôle", b.cycle(8, 6), 0)
}

func TestListeRemplieApresVide(t *testing.T) {
	b := nouveauBancAvec(paris(8, 0), fauxFichier{})
	b.trains("SGL", 810)
	b.cycle(8, 0)
	b.service.changerListe(favoris.Liste{Favoris: []favoris.Favori{favori("SGL")}}, "liste modifiée")
	recues := b.cycle(8, 1)
	attendre(t, "liste remplie", recues, 1)
	if recues[0] == vide0800 || recues[0][:11] != "horaires-1 " {
		t.Errorf("liste remplie : %q", recues)
	}
}
