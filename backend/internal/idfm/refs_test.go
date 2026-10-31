package idfm

import "testing"

func TestConversions(t *testing.T) {
	cas := []struct {
		conv           func(string) (string, bool)
		entree, sortie string
	}{
		{ArretSIRI, "stop_area:IDFM:68266", "STIF:StopArea:SP:68266:"},
		{ArretNavitia, "STIF:StopArea:SP:68266:", "stop_area:IDFM:68266"},
		{LigneSIRI, "line:IDFM:C01742", "STIF:Line::C01742:"},
		{LigneNavitia, "STIF:Line::C01742:", "line:IDFM:C01742"},
	}
	for _, c := range cas {
		if got, ok := c.conv(c.entree); !ok || got != c.sortie {
			t.Errorf("%q → %q, attendu %q", c.entree, got, c.sortie)
		}
	}
}

func TestConversionsRefusees(t *testing.T) {
	for _, faux := range []string{"", "STIF:StopPoint:Q:22080:", "STIF:StopArea:SP::", "STIF:StopArea:SP:1:2:"} {
		if _, ok := ArretNavitia(faux); ok {
			t.Errorf("ArretNavitia(%q) accepté", faux)
		}
	}
}
