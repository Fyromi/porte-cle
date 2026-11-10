package api

import (
	"context"
	"errors"
	"io/fs"
	"net/http"
	"net/http/httptest"
	"strings"
	"testing"
	"testing/fstest"

	"porte-cle/backend/internal/envoi"
	"porte-cle/backend/internal/favoris"
	"porte-cle/backend/internal/idfm"
)

// fauxStockage : favoris.json en mémoire ; panne simule le NAS injoignable
type fauxStockage struct {
	liste favoris.Liste
	panne error
}

func (f *fauxStockage) Lire() (favoris.Liste, error) { return f.liste, f.panne }
func (f *fauxStockage) Ecrire(l favoris.Liste) error {
	if f.panne == nil {
		f.liste = l
	}
	return f.panne
}

// fausseBoucle : garde la dernière liste transmise
type fausseBoucle struct{ recue *favoris.Liste }

func (f *fausseBoucle) NouvelleListe(l favoris.Liste) { f.recue = &l }
func (f *fausseBoucle) ToutEnvoyer()                  {}
func (f *fausseBoucle) Etat() envoi.Etat              { return envoi.Etat{Statut: envoi.StatutOK} }

// fauxCatalogue : une ligne de métro, rien d'autre
type fauxCatalogue struct{}

func (fauxCatalogue) LignesDuMode(_ context.Context, mode string) ([]idfm.Ligne, error) {
	if mode != "Metro" {
		return nil, nil
	}
	return []idfm.Ligne{{Ref: "STIF:Line::C01371:", Mode: "Metro", Code: "1"}}, nil
}
func (fauxCatalogue) ChercherLignes(context.Context, string, string) ([]idfm.Ligne, error) {
	return nil, errors.New("PRIM 500")
}
func (fauxCatalogue) ArretsDeLigne(_ context.Context, ligne string) ([]idfm.Arret, error) {
	return []idfm.Arret{{Nom: "Commun", Ref: "STIF:StopArea:SP:1:"}, {Nom: "Seulement " + ligne, Ref: "STIF:StopArea:SP:" + ligne + ":"}}, nil
}
func (fauxCatalogue) Passages(context.Context, string) ([]idfm.Passage, error) { return nil, nil }

// banc : l'API complète sur ses faux, et une requête à lui faire
type banc struct {
	stockage *fauxStockage
	boucle   *fausseBoucle
	routes   http.Handler
}

func nouveauBanc() *banc {
	b := &banc{stockage: &fauxStockage{}, boucle: &fausseBoucle{}}
	var frontend fs.FS = fstest.MapFS{"index.html": {Data: []byte("<!doctype html>")}}
	b.routes = Nouvelle(b.stockage, b.boucle, fauxCatalogue{}).Routes(frontend)
	return b
}

func (b *banc) requete(t *testing.T, methode, url, corps string) *httptest.ResponseRecorder {
	t.Helper()
	rep := httptest.NewRecorder()
	b.routes.ServeHTTP(rep, httptest.NewRequest(methode, url, strings.NewReader(corps)))
	return rep
}
