package envoi

import (
	"strings"
	"testing"
)

func TestDemarrage(t *testing.T) {
	b := nouveauBanc(paris(8, 0))
	b.trains("SGL", 810, 820, 830)
	b.trains("Cergy", 815, 845)
	recues := b.cycle(8, 0)
	attendre(t, "démarrage", recues, 2)
	if recues[0] != "horaires-1 PC3;08:00:00;1/2;RER A|VdE|SGL|08:10,08:20,08:30" ||
		recues[1] != "horaires-2 PC3;08:00:00;2/2;RER A|VdE|Cergy|08:15,08:45" {
		t.Errorf("démarrage : %q", recues)
	}
	if b.source.appels != 1 {
		t.Errorf("même arrêt interrogé %d fois", b.source.appels)
	}
	attendre(t, "rien de nouveau", b.cycle(8, 1), 0)
}

func TestRetard(t *testing.T) {
	b := nouveauBanc(paris(8, 0))
	b.trains("SGL", 810, 820, 830)
	b.cycle(8, 0)
	b.trains("SGL", 812, 820, 830)
	recues := b.cycle(8, 2)
	attendre(t, "retard", recues, 1)
	if !strings.HasSuffix(recues[0], "SGL|08:12,08:20,08:30") {
		t.Errorf("retard : %q", recues)
	}
}

func TestUnEnvoiParMinute(t *testing.T) {
	b := nouveauBanc(paris(8, 0))
	b.trains("SGL", 810, 820, 830)
	b.cycle(8, 0)
	b.trains("SGL", 812, 820, 830)
	b.cycle(8, 2)
	b.trains("SGL", 813, 820, 830)
	attendre(t, "même minute", b.cycle(8, 2), 0)
	attendre(t, "minute suivante", b.cycle(8, 3), 1)
}

func TestControle(t *testing.T) {
	b := nouveauBanc(paris(9, 0))
	b.trains("SGL", 1000, 1010, 1020)
	b.trains("Cergy", 1000, 1030, 1040)
	b.cycle(9, 0)
	for m := 1; m <= 4; m++ {
		attendre(t, "avant 5 min", b.cycle(9, m), 0)
	}
	recues := b.cycle(9, 5)
	attendre(t, "contrôle de 09:05", recues, 1)
	suivant := b.cycle(9, 10)
	attendre(t, "contrôle de 09:10", suivant, 1)
	if !strings.HasPrefix(recues[0], "horaires-1 ") || !strings.HasPrefix(suivant[0], "horaires-2 ") {
		t.Errorf("chacun son tour : %q puis %q", recues, suivant)
	}
}
