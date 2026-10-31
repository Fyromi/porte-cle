package api

import (
	"encoding/json"
	"errors"
	"log"
	"net/http"

	"porte-cle/backend/internal/idfm"
)

// repondre en JSON
func repondre(w http.ResponseWriter, code int, v any) {
	w.Header().Set("Content-Type", "application/json; charset=utf-8")
	w.Header().Set("Cache-Control", "no-store")
	w.WriteHeader(code)
	if err := json.NewEncoder(w).Encode(v); err != nil {
		log.Printf("réponse non envoyée : %v", err)
	}
}

// erreur : {"erreur": "..."}. Le frontend n'affiche tel quel que le message
// d'un 400 (saisie refusée) ; le reste devient « Problème interne ».
func erreur(w http.ResponseWriter, code int, message string) {
	repondre(w, code, map[string]string{"erreur": message})
}

// erreurPRIM : une recherche a échoué côté PRIM, ou l'identifiant reçu est
// mal formé
func erreurPRIM(w http.ResponseWriter, err error) {
	var ref idfm.ErreurRef
	if errors.As(err, &ref) {
		erreur(w, http.StatusBadRequest, err.Error())
		return
	}
	log.Printf("PRIM : %v", err)
	erreur(w, http.StatusBadGateway, err.Error())
}
