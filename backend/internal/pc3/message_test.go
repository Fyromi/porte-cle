package pc3

import (
	"strings"
	"testing"
	"time"

	"porte-cle/backend/internal/heure"
)

func paris(hh, mm, ss int) time.Time {
	return time.Date(2026, 10, 31, hh, mm, ss, 0, heure.Paris)
}

func TestTexte(t *testing.T) {
	m := Message{
		Envoi: paris(12, 41, 17), Position: 1, Total: 2,
		Ligne: "M1", Arret: "Nation", Direction: "Chateau de Vincennes",
		Passages: []time.Time{paris(12, 43, 0), paris(12, 46, 0), paris(12, 49, 0)},
	}
	texte, err := m.Texte()
	if err != nil {
		t.Fatal(err)
	}
	attendu := "PC3;12:41:17;1/2;M1|Nation|Chateau de Vincennes|12:43,12:46,12:49"
	if texte != attendu {
		t.Errorf("\n reçu    %s\n attendu %s", texte, attendu)
	}
}

func TestTexteUTC(t *testing.T) {
	// Une heure en UTC doit partir en heure de Paris
	m := Message{Envoi: paris(12, 0, 0).UTC(), Position: 1, Total: 1, Ligne: "P", Arret: "Esbly", Direction: "Paris Est",
		Passages: []time.Time{paris(12, 5, 0).UTC()}}
	texte, _ := m.Texte()
	if texte != "PC3;12:00:00;1/1;P|Esbly|Paris Est|12:05" {
		t.Errorf("reçu %s", texte)
	}
}

func TestTexteAucunPassage(t *testing.T) {
	m := Message{Envoi: paris(23, 59, 0), Position: 2, Total: 2, Ligne: "TER", Arret: "Belfort", Direction: "Mulhouse"}
	texte, _ := m.Texte()
	if !strings.HasSuffix(texte, "|Mulhouse|-") {
		t.Errorf("reçu %s", texte)
	}
}

func TestTexteSixPassagesAuPlus(t *testing.T) {
	m := Message{Envoi: paris(10, 0, 0), Position: 1, Total: 1, Ligne: "M14", Arret: "Bercy", Direction: "Orly"}
	for i := range 9 {
		m.Passages = append(m.Passages, paris(10, i+1, 0))
	}
	texte, _ := m.Texte()
	if !strings.HasSuffix(texte, "|10:01,10:02,10:03,10:04,10:05,10:06") {
		t.Errorf("reçu %s", texte)
	}
}

func TestTextePlaceInvalide(t *testing.T) {
	for _, p := range [][2]int{{0, 1}, {3, 2}, {1, 26}} {
		m := Message{Envoi: paris(10, 0, 0), Position: p[0], Total: p[1], Ligne: "A", Arret: "x", Direction: "y"}
		if _, err := m.Texte(); err == nil {
			t.Errorf("place %d/%d acceptée", p[0], p[1])
		}
	}
}

func TestTexteVide(t *testing.T) {
	if texte := TexteVide(paris(18, 5, 9)); texte != "PC3;18:05:09;0/0" {
		t.Errorf("reçu %s", texte)
	}
}
