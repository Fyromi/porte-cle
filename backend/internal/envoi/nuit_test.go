package envoi

import "testing"

func TestNuit(t *testing.T) {
	veille := paris(23, 59).AddDate(0, 0, -1)
	b := nouveauBanc(veille)
	b.trains("SGL", 2359)
	b.cycleLe(veille)
	appels := b.source.appels

	attendre(t, "03:00", b.cycle(3, 0), 0)
	if b.source.appels != appels {
		t.Errorf("IDFM interrogé la nuit")
	}
	b.trains("SGL", 610, 620)
	b.trains("Cergy", 615)
	attendre(t, "reprise de 05:59", b.cycle(5, 59), 2)
}
