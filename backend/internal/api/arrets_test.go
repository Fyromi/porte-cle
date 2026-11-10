package api

import (
	"encoding/json"
	"net/http"
	"testing"
)

// Deux lignes (une région TER) : leurs arrêts réunis, l'arrêt commun une fois
func TestArretsPlusieursLignes(t *testing.T) {
	b := nouveauBanc()
	rep := b.requete(t, "GET", "/api/arrets?ligne_refs=2,3", "")
	var arrets []Arret
	if err := json.Unmarshal(rep.Body.Bytes(), &arrets); rep.Code != http.StatusOK || err != nil || len(arrets) != 3 {
		t.Errorf("%d %s", rep.Code, rep.Body)
	}
}
