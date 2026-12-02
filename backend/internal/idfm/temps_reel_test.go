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

// Heure vide : l'heure d'arrivée sert à défaut ; un train
// sans aucune heure est écarté, sans rendre la réponse illisible
func TestPassagesHeureVide(t *testing.T) {
	visites := `{"Siri":{"ServiceDelivery":{"StopMonitoringDelivery":[{"MonitoredStopVisit":[
	{"MonitoredVehicleJourney":{"DestinationRef":{"value":"B"},"MonitoredCall":{"ExpectedDepartureTime":"","ExpectedArrivalTime":"2026-12-02T18:00:00.000Z"}}},
	{"MonitoredVehicleJourney":{"DestinationRef":{"value":"B"},"MonitoredCall":{"ExpectedDepartureTime":"","ExpectedArrivalTime":""}}}]}]}}}`
	c := clientTest(t, map[string]string{"/stop-monitoring": visites})
	passages, err := c.Passages(context.Background(), valDEurope)
	if err != nil {
		t.Fatal(err)
	}
	if len(passages) != 1 || !passages[0].Heure.Equal(time.Date(2026, 12, 2, 18, 0, 0, 0, time.UTC)) {
		t.Errorf("passages : %+v", passages)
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
