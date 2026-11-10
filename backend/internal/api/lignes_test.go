package api

import (
	"porte-cle/backend/internal/idfm"

	"net/http"
	"strings"
	"testing"
)

func TestLignes(t *testing.T) {
	b := nouveauBanc()
	rep := b.requete(t, "GET", "/api/lignes?reseau=idfm&onglet=metro", "")
	if rep.Code != http.StatusOK || !strings.Contains(rep.Body.String(), `"ligne":"M1"`) {
		t.Errorf("%d %s", rep.Code, rep.Body)
	}
}

func TestLignesRefusees(t *testing.T) {
	b := nouveauBanc()
	if rep := b.requete(t, "GET", "/api/lignes?reseau=idfm&onglet=bateau", ""); rep.Code != http.StatusBadRequest {
		t.Errorf("onglet inconnu : %d", rep.Code)
	}
	if rep := b.requete(t, "GET", "/api/lignes?reseau=idfm&onglet=bus&q=21", ""); rep.Code != http.StatusBadGateway {
		t.Errorf("PRIM en panne : %d", rep.Code)
	}
	if rep := b.requete(t, "GET", "/api/lignes?reseau=idfm&onglet=bus", ""); rep.Body.String() != "[]\n" {
		t.Errorf("bus sans numéro : %s", rep.Body)
	}
}

// Train : le Transilien seulement ; les TER ont leur propre onglet
func TestOngletsTrain(t *testing.T) {
	train, _ := onglet("idfm", "train")
	ter, ok := onglet("idfm", "ter")
	if len(train.modes) != 1 || train.modes[0] != "LocalTrain" || !ok || ter.modes[0] != "regionalRail" {
		t.Errorf("train %v, ter %v", train.modes, ter.modes)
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
