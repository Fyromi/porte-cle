package idfm

import (
	"context"
	"errors"
	"testing"
	"time"
)

const valDEurope = "STIF:StopArea:SP:68266:"

func passagesValDEurope(t *testing.T) []Passage {
	t.Helper()
	c := clientTest(t, map[string]string{"/stop-monitoring": fichierTest(t, "val_d_europe.json")})
	passages, err := c.Passages(context.Background(), valDEurope)
	if err != nil {
		t.Fatal(err)
	}
	return passages
}

func TestPassages(t *testing.T) {
	passages := passagesValDEurope(t)
	// Écartés : le train supprimé, celui qui finit ici, celui sans terminus
	if len(passages) != 3 {
		t.Fatalf("%d passages : %+v", len(passages), passages)
	}
	cergy := passages[2]
	if cergy.Destination != "Cergy le Haut" || !cergy.Heure.Equal(time.Date(2026, 10, 31, 14, 16, 37, 0, time.UTC)) {
		t.Errorf("heure d'arrivée à défaut de départ : %+v", cergy)
	}
}

func TestPassagesErreurs(t *testing.T) {
	c := clientTest(t, nil)
	var e ErreurHTTP
	if _, err := c.Passages(context.Background(), valDEurope); !errors.As(err, &e) || e.Code != 404 {
		t.Errorf("PRIM en erreur : %v", err)
	}
	var ref ErreurRef
	if _, err := c.Passages(context.Background(), "n'importe quoi"); !errors.As(err, &ref) {
		t.Errorf("identifiant mal formé : %v", err)
	}
}
