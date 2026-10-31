package envoi

import (
	"testing"
	"time"

	"porte-cle/backend/internal/heure"
)

func paris(hh, mm int) time.Time {
	return time.Date(2026, 10, 31, hh, mm, 0, 0, heure.Paris)
}

// heures(1010, 1020) : 10:10 et 10:20
func heures(hhmm ...int) []time.Time {
	var ts []time.Time
	for _, h := range hhmm {
		ts = append(ts, paris(h/100, h%100))
	}
	return ts
}

var casRaison = []struct {
	nom              string
	envoyes, actuels []time.Time
	maintenant       time.Time
	attendu          string
}{
	{"rien de nouveau", heures(1010, 1020, 1030), heures(1010, 1020, 1030, 1040), paris(10, 5), ""},
	{"un train parti", heures(1010, 1020, 1030, 1040), heures(1020, 1030, 1040), paris(10, 11), ""},
	{"2e passage décalé", heures(1010, 1020, 1030), heures(1010, 1021, 1030), paris(10, 5), "passage décalé"},
	{"3e passage décalé", heures(1010, 1020, 1030, 1040), heures(1010, 1020, 1031, 1040), paris(10, 5), ""},
	{"train supprimé", heures(1010, 1020, 1030), heures(1010, 1030), paris(10, 5), "passage supprimé ou ajouté"},
	{"train ajouté", heures(1010, 1020, 1030), heures(1010, 1015, 1020, 1030), paris(10, 5), "passage supprimé ou ajouté"},
	{"7e train 1 min après le 6e", heures(1001, 1002, 1003, 1004, 1005, 1006), heures(1001, 1002, 1003, 1004, 1005, 1006, 1007), paris(10, 0), ""},
	{"plus que 2", heures(1010, 1020, 1030), heures(1020, 1030, 1040), paris(10, 11), "plus que 2 passages"},
	{"plus que 2, rien d'autre connu", heures(1010, 1020, 1030), heures(1020, 1030), paris(10, 11), ""},
	{"plus aucun train", heures(1010, 1020), nil, paris(10, 5), "passage supprimé ou ajouté"},
	{"premier train", nil, heures(1010), paris(10, 5), "plus que 2 passages"},
}

func TestRaison(t *testing.T) {
	for _, c := range casRaison {
		if got := raison(c.envoyes, c.actuels, c.maintenant); got != c.attendu {
			t.Errorf("%s : %q, attendu %q", c.nom, got, c.attendu)
		}
	}
}

func TestEstLaNuit(t *testing.T) {
	nuit := map[time.Time]bool{
		paris(0, 0): true, paris(5, 58): true, paris(5, 59): false, paris(12, 0): false, paris(23, 59): false,
	}
	for t0, attendu := range nuit {
		if EstLaNuit(t0) != attendu {
			t.Errorf("%s : nuit = %v", t0.Format("15:04"), !attendu)
		}
	}
}
