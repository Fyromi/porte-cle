package favoris

import "testing"

var casASCII = map[string]string{
	"Châtelet - Les Halles":    "Chatelet - Les Halles",
	"Saint-Rémy-lès-Chevreuse": "Saint-Remy-les-Chevreuse",
	"Val d’Europe":             "Val d'Europe",
	"  Gare   de l'Est ":       "Gare de l'Est",
	"Œuf ☃ cœur":               "OEuf coeur",
}

func TestASCII(t *testing.T) {
	for entree, attendu := range casASCII {
		if got := ASCII(entree); got != attendu {
			t.Errorf("ASCII(%q) = %q, attendu %q", entree, got, attendu)
		}
	}
}

var casProposer = map[string]string{
	"Saint-Germain-en-Laye":                     "Saint-Germain-en-Laye", // tient : inchangé
	"Aéroport Charles de Gaulle 2 (Terminal 2)": "Aeroport CDG 2",
	"Saint-Rémy-lès-Chevreuse, gare":            "St-Remy-les-Chevreuse g.",
	"Villiers-le-Bel - Gonesse - Arnouville":    "Villiers-le-Bel-Gonesse.",
	"Marne-la-Vallée Chessy":                    "Marne-la-Vallee Chessy",
}

func TestProposer(t *testing.T) {
	for entree, attendu := range casProposer {
		if got := Proposer(entree, MaxDirection); got != attendu {
			t.Errorf("Proposer(%q) = %q, attendu %q", entree, got, attendu)
		}
	}
}

var casNomLigne = []struct{ mode, code, attendu string }{
	{"Metro", "14", "M14"},
	{"RapidTransit", "B", "RER B"},
	{"LocalTrain", "P", "P"},
	{"Tramway", "T3a", "T3a"},
	{"regionalRail", "TER", "TER"},
}

func TestNomLigne(t *testing.T) {
	for _, c := range casNomLigne {
		if got := NomLigne(c.mode, c.code); got != c.attendu {
			t.Errorf("NomLigne(%q, %q) = %q, attendu %q", c.mode, c.code, got, c.attendu)
		}
	}
}
