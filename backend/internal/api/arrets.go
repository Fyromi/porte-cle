package api

import (
	"cmp"
	"context"
	"net/http"
	"slices"

	"porte-cle/backend/internal/favoris"
	"porte-cle/backend/internal/idfm"
)

// Arret proposé au frontend
type Arret struct {
	Arret    string `json:"arret"` // nom pour le porte-clé : ASCII, raccourci, modifiable
	Nom      string `json:"nom"`   // nom complet
	Ville    string `json:"ville"`
	ArretRef string `json:"arret_ref"`
}

// GET /api/arrets?ligne_refs=a,b : les arrêts des lignes, par ordre alphabétique
func (a *API) arrets(w http.ResponseWriter, r *http.Request) {
	trouves, err := a.arretsDesLignes(r.Context(), lignesDemandees(r.URL.Query()))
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

// arretsDesLignes : les arrêts de toutes les lignes, chacun une seule fois
func (a *API) arretsDesLignes(ctx context.Context, lignes []string) ([]idfm.Arret, error) {
	var arrets []idfm.Arret
	vus := map[string]bool{}
	for _, ligne := range lignes {
		trouves, err := a.catalogue.ArretsDeLigne(ctx, ligne)
		if err != nil {
			return nil, err
		}
		for _, t := range trouves {
			if !vus[t.Ref] {
				vus[t.Ref] = true
				arrets = append(arrets, t)
			}
		}
	}
	return arrets, nil
}
