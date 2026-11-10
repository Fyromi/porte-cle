package favoris

import (
	"fmt"
	"testing"
)

func favoriValide() Favori {
	return Favori{
		Ville: "Serris", Ligne: "RER A", Arret: "Val d'Europe", Direction: "Saint-Germain-en-Laye",
		Couleur: "EB2132", CouleurTexte: "FFFFFF",
		Source: SourceIDFM, ArretRef: "STIF:StopArea:SP:68266:", LigneRefs: []string{"STIF:Line::C01742:"},
		DestinationRef: "STIF:StopArea:SP:43198:",
	}
}

// Chaque modification rend le favori invalide
var favorisInvalides = map[string]func(*Favori){
	"ligne trop longue": func(f *Favori) { f.Ligne = "RER A++" },
	"séparateur":        func(f *Favori) { f.Arret = "Nation|Paris" },
	"virgule":           func(f *Favori) { f.Direction = "Paris, Est" },
	"vide":              func(f *Favori) { f.Direction = "" },
	"accent":            func(f *Favori) { f.Arret = "Châtelet" },
	"réseau":            func(f *Favori) { f.Source = "sncf" },
	"sans terminus":     func(f *Favori) { f.DestinationRef = "" },
	"sans ligne":        func(f *Favori) { f.LigneRefs = nil },
	"couleur":           func(f *Favori) { f.Couleur = "red;x" },
}

func TestValider(t *testing.T) {
	if err := (Liste{Favoris: []Favori{favoriValide()}}).Valider(); err != nil {
		t.Fatalf("favori valide refusé : %v", err)
	}
	for nom, modifier := range favorisInvalides {
		f := favoriValide()
		modifier(&f)
		if (Liste{Favoris: []Favori{f}}).Valider() == nil {
			t.Errorf("%s : accepté", nom)
		}
	}
}

func TestValiderDoublon(t *testing.T) {
	if (Liste{Favoris: []Favori{favoriValide(), favoriValide()}}).Valider() == nil {
		t.Error("deux favoris identiques acceptés")
	}
}

func TestValiderTrop(t *testing.T) {
	var l Liste
	for i := range MaxFavoris + 1 {
		f := favoriValide()
		f.Direction = fmt.Sprintf("Terminus %d", i)
		l.Favoris = append(l.Favoris, f)
	}
	if l.Valider() == nil {
		t.Errorf("%d favoris acceptés", len(l.Favoris))
	}
}

func TestNormaliser(t *testing.T) {
	l := Liste{Favoris: []Favori{favoriValide()}}
	l.Favoris[0].Arret = " Châtelet - Les Halles "
	l.Normaliser()
	if l.Favoris[0].Arret != "Chatelet - Les Halles" {
		t.Errorf("Normaliser : %q", l.Favoris[0].Arret)
	}
}

// Ancien format (une seule ligne) : converti à la lecture, jamais réécrit
func TestNormaliserAncienneLigne(t *testing.T) {
	f := favoriValide()
	f.LigneRefs, f.AncienneLigneRef = nil, "STIF:Line::C01742:"
	l := Liste{Favoris: []Favori{f}}
	l.Normaliser()
	if g := l.Favoris[0]; len(g.LigneRefs) != 1 || g.LigneRefs[0] != "STIF:Line::C01742:" || g.AncienneLigneRef != "" {
		t.Errorf("converti : %+v", g)
	}
}
