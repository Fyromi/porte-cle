package api

import (
	"testing"

	"porte-cle/backend/internal/idfm"
)

// Trois lignes « TER Normandie » et deux orthographes du Centre : deux pastilles
var lignesTER = []idfm.Ligne{
	{Ref: "N1", Mode: "regionalRail", Code: "TER", Nom: "TER Normandie"},
	{Ref: "N2", Mode: "regionalRail", Code: "TER", Nom: "TER Normandie"},
	{Ref: "C1", Mode: "regionalRail", Code: "TER", Nom: "TER Centre - Val de Loire"},
	{Ref: "C2", Mode: "regionalRail", Code: "TER", Nom: "TER Centre - Val-de-Loire"},
	{Ref: "N3", Mode: "regionalRail", Code: "TER", Nom: "TER Normandie"},
}

func TestRegrouper(t *testing.T) {
	lignes := presenterLignes(lignesTER)
	if len(lignes) != 2 {
		t.Fatalf("%d pastilles : %+v", len(lignes), lignes)
	}
	centre, normandie := lignes[0], lignes[1]
	if centre.Precision != "Centre - Val de Loire" || len(centre.LigneRefs) != 2 ||
		normandie.Precision != "Normandie" || len(normandie.LigneRefs) != 3 || normandie.Ligne != "TER" {
		t.Errorf("%+v", lignes)
	}
}

func TestPrecision(t *testing.T) {
	cas := map[[2]string]string{{"TER", "TER Normandie"}: "Normandie", {"1", "1"}: "", {"21", "21"}: ""}
	for codeNom, attendu := range cas {
		if got := precision(idfm.Ligne{Code: codeNom[0], Nom: codeNom[1]}); got != attendu {
			t.Errorf("%v : %q, attendu %q", codeNom, got, attendu)
		}
	}
}
