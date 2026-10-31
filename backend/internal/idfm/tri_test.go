package idfm

import (
	"testing"
	"time"

	"porte-cle/backend/internal/heure"
)

func utc(hh, mm, ss int) time.Time {
	return time.Date(2026, 10, 31, hh, mm, ss, 0, time.UTC)
}

func TestFiltrer(t *testing.T) {
	passages := []Passage{
		{LigneRef: "L", DestinationRef: "D", Heure: utc(14, 21, 40)}, // → 14:21
		{LigneRef: "L", DestinationRef: "D", Heure: utc(14, 10, 50)}, // → 14:10, sa minute est en cours
		{LigneRef: "L", DestinationRef: "D", Heure: utc(14, 9, 50)},  // → 14:09 : parti
		{LigneRef: "L", DestinationRef: "D", Heure: utc(14, 21, 10)}, // → 14:21 : doublon
		{LigneRef: "L", DestinationRef: "autre", Heure: utc(14, 15, 0)},
		{LigneRef: "autre", DestinationRef: "D", Heure: utc(14, 15, 0)},
	}
	got := Filtrer(passages, "L", "D", utc(14, 10, 30))
	if len(got) != 2 || hhmm(got[0]) != "15:10" || hhmm(got[1]) != "15:21" {
		t.Errorf("Filtrer : %v", got)
	}
}

func TestDestinations(t *testing.T) {
	got := Destinations(passagesValDEurope(t), "STIF:Line::C01742:", utc(14, 0, 0))
	// 13:54 est parti : un seul train vers chaque terminus, triés par nom
	if len(got) != 2 || got[0].Nom != "Cergy le Haut" || got[1].Passages != 1 {
		t.Errorf("Destinations : %+v", got)
	}
}

func hhmm(t time.Time) string {
	return t.In(heure.Paris).Format("15:04")
}
