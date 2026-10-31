package api

import (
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
