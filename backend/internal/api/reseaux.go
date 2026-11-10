package api

import (
	"net/http"

	"porte-cle/backend/internal/favoris"
)

// Reseau : première étape du choix d'un favori. Son ID est la "source" du
// favori.
type Reseau struct {
	ID      string   `json:"id"`
	Nom     string   `json:"nom"`
	Onglets []Onglet `json:"onglets"`
}

// Onglet : une famille de lignes (Métro, RER…), deuxième étape
type Onglet struct {
	ID        string   `json:"id"`
	Nom       string   `json:"nom"`
	Recherche bool     `json:"recherche"` // trop de lignes : on cherche par numéro
	Liste     bool     `json:"liste"`     // lignes en liste (nom et trajet) plutôt qu'en pastilles
	modes     []string // modes Navitia regroupés dans l'onglet
}

var reseaux = []Reseau{{
	ID:  favoris.SourceIDFM,
	Nom: "Île-de-France",
	Onglets: []Onglet{
		{ID: "metro", Nom: "Métro", modes: []string{"Metro"}},
		{ID: "rer", Nom: "RER", modes: []string{"RapidTransit"}},
		{ID: "train", Nom: "Train", modes: []string{"LocalTrain"}}, // Transilien
		// À part, en liste : une dizaine de lignes toutes nommées « TER »,
		// distinguées par leur région et leur trajet
		{ID: "ter", Nom: "TER", Liste: true, modes: []string{"regionalRail"}},
		{ID: "tram", Nom: "Tram", modes: []string{"Tramway"}},
		{ID: "bus", Nom: "Bus", Recherche: true, modes: []string{"Bus"}},
	},
}}

// GET /api/reseaux
func (a *API) reseaux(w http.ResponseWriter, _ *http.Request) {
	repondre(w, http.StatusOK, reseaux)
}

// onglet : l'onglet id du réseau reseau
func onglet(reseau, id string) (Onglet, bool) {
	for _, r := range reseaux {
		for _, o := range r.Onglets {
			if r.ID == reseau && o.ID == id {
				return o, true
			}
		}
	}
	return Onglet{}, false
}
