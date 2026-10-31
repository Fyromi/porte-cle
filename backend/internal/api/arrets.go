package api

import (
	"cmp"
	"net/http"
	"slices"

	"porte-cle/backend/internal/favoris"
)

// Arret proposé au frontend
type Arret struct {
	Arret    string `json:"arret"` // nom pour le porte-clé : ASCII, raccourci, modifiable
	Nom      string `json:"nom"`   // nom complet
	Ville    string `json:"ville"`
	ArretRef string `json:"arret_ref"`
}

// GET /api/arrets?ligne_ref=... : les arrêts de la ligne, par ordre alphabétique
func (a *API) arrets(w http.ResponseWriter, r *http.Request) {
	trouves, err := a.catalogue.ArretsDeLigne(r.Context(), r.URL.Query().Get("ligne_ref"))
	if err != nil {
		erreurPRIM(w, err)
		return
	}
	arrets := make([]Arret, len(trouves))
	for i, t := range trouves {
		arrets[i] = Arret{
			Arret:    favoris.Proposer(t.Nom, favoris.MaxArret),
			Nom:      t.Nom,
			Ville:    favoris.ASCII(t.Ville),
			ArretRef: t.Ref,
		}
	}
	slices.SortFunc(arrets, func(x, y Arret) int { return cmp.Compare(x.Arret, y.Arret) })
	repondre(w, http.StatusOK, arrets)
}
