// Package api : les routes HTTP du frontend. Pas d'authentification ici :
// un mot de passe se met dans le reverse proxy, sans toucher au code.
package api

import (
	"context"
	"io/fs"
	"net/http"
	"sync"

	"porte-cle/backend/internal/envoi"
	"porte-cle/backend/internal/favoris"
	"porte-cle/backend/internal/idfm"
)

// Stockage : favoris.json
type Stockage interface {
	Lire() (favoris.Liste, error)
	Ecrire(favoris.Liste) error
}

// Boucle : le service d'envoi
type Boucle interface {
	NouvelleListe(favoris.Liste)
	ToutEnvoyer()
	Etat() envoi.Etat
}

// Catalogue : ce que le frontend propose (API PRIM)
type Catalogue interface {
	LignesDuMode(ctx context.Context, mode string) ([]idfm.Ligne, error)
	ChercherLignes(ctx context.Context, mode, q string) ([]idfm.Ligne, error)
	ArretsDeLigne(ctx context.Context, ligneRef string) ([]idfm.Arret, error)
	Passages(ctx context.Context, arretRef string) ([]idfm.Passage, error)
}

// API du backend
type API struct {
	stockage  Stockage
	boucle    Boucle
	catalogue Catalogue
	ecriture  sync.Mutex // un enregistrement de la liste à la fois
}

// Nouvelle API
func Nouvelle(stockage Stockage, boucle Boucle, catalogue Catalogue) *API {
	return &API{stockage: stockage, boucle: boucle, catalogue: catalogue}
}

// Routes de l'API, et le frontend sur "/"
func (a *API) Routes(frontend fs.FS) http.Handler {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /api/favoris", a.lireFavoris)
	mux.HandleFunc("PUT /api/favoris", a.ecrireFavoris)
	mux.HandleFunc("GET /api/reseaux", a.reseaux)
	mux.HandleFunc("GET /api/lignes", a.lignes)
	mux.HandleFunc("GET /api/arrets", a.arrets)
	mux.HandleFunc("GET /api/directions", a.directions)
	mux.HandleFunc("GET /api/etat", a.etat)
	mux.HandleFunc("POST /api/envoyer", a.envoyer)
	mux.Handle("GET /", http.FileServerFS(frontend))
	return memeSite(mux)
}
