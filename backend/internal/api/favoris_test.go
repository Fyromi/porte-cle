package api

import (
	"errors"
	"net/http"
	"net/http/httptest"
	"testing"
)

const favoriJSON = `{"favoris":[{"ville":"Paris","ligne":"M1","arret":"Nation","direction":"Château de Vincennes",
 "source":"idfm","arret_ref":"STIF:StopArea:SP:71673:","ligne_ref":"STIF:Line::C01371:",
 "destination_ref":"STIF:StopPoint:Q:22104:"}]}`

func TestEcrireFavoris(t *testing.T) {
	b := nouveauBanc()
	if rep := b.requete(t, "PUT", "/api/favoris", favoriJSON); rep.Code != http.StatusOK {
		t.Fatalf("%d %s", rep.Code, rep.Body)
	}
	if b.stockage.liste.Favoris[0].Direction != "Chateau de Vincennes" {
		t.Errorf("enregistré sans conversion ASCII : %+v", b.stockage.liste)
	}
	if b.boucle.recue == nil {
		t.Error("liste pas transmise à la boucle d'envoi")
	}
}

func TestEcrireFavorisRefuses(t *testing.T) {
	b := nouveauBanc()
	invalide := `{"favoris":[{"ligne":"M1","arret":"Nation|x"}]}`
	if rep := b.requete(t, "PUT", "/api/favoris", invalide); rep.Code != http.StatusBadRequest {
		t.Errorf("liste invalide : %d", rep.Code)
	}
	b.stockage.panne = errors.New("NAS")
	if rep := b.requete(t, "PUT", "/api/favoris", favoriJSON); rep.Code != http.StatusServiceUnavailable {
		t.Errorf("NAS injoignable : %d", rep.Code)
	}
	if b.boucle.recue != nil {
		t.Error("liste non enregistrée transmise quand même")
	}
}

func TestAutreSite(t *testing.T) {
	b := nouveauBanc()
	req := httptest.NewRequest("POST", "/api/envoyer", nil)
	req.Header.Set("Sec-Fetch-Site", "cross-site")
	rep := httptest.NewRecorder()
	b.routes.ServeHTTP(rep, req)
	if rep.Code != http.StatusForbidden {
		t.Errorf("requête d'un autre site : %d", rep.Code)
	}
}
