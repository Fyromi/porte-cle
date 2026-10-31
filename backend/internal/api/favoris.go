package api

import (
	"encoding/json"
	"log"
	"net/http"

	"porte-cle/backend/internal/favoris"
)

// tailleMax d'une liste envoyée par le frontend (25 favoris font ~10 Ko)
const tailleMax = 64 << 10

// GET /api/favoris : le contenu de favoris.json
func (a *API) lireFavoris(w http.ResponseWriter, _ *http.Request) {
	l, err := a.stockage.Lire()
	if err != nil {
		log.Printf("favoris.json : %v", err)
		erreur(w, http.StatusServiceUnavailable, err.Error())
		return
	}
	repondre(w, http.StatusOK, l)
}

// PUT /api/favoris : remplace toute la liste (ordre compris), l'enregistre,
// puis tous les favoris partent aussitôt vers le porte-clé
func (a *API) ecrireFavoris(w http.ResponseWriter, r *http.Request) {
	l, err := lireListe(w, r)
	if err != nil {
		erreur(w, http.StatusBadRequest, err.Error())
		return
	}
	a.ecriture.Lock()
	defer a.ecriture.Unlock()
	if err := a.stockage.Ecrire(l); err != nil {
		log.Printf("favoris.json non enregistré : %v", err)
		erreur(w, http.StatusServiceUnavailable, err.Error())
		return
	}
	a.boucle.NouvelleListe(l)
	repondre(w, http.StatusOK, l)
}

// lireListe : la liste envoyée par le frontend, convertie en ASCII et validée
func lireListe(w http.ResponseWriter, r *http.Request) (favoris.Liste, error) {
	l := favoris.Liste{Favoris: []favoris.Favori{}}
	dec := json.NewDecoder(http.MaxBytesReader(w, r.Body, tailleMax))
	dec.DisallowUnknownFields()
	if err := dec.Decode(&l); err != nil {
		return l, err
	}
	l.Normaliser()
	return l, l.Valider()
}
