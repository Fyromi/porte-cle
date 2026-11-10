package api

import (
	"cmp"
	"context"
	"net/http"
	"slices"
	"strings"

	"porte-cle/backend/internal/favoris"
	"porte-cle/backend/internal/idfm"
)

// Ligne proposée au frontend
type Ligne struct {
	Ligne        string `json:"ligne"`     // nom qui donne le bon logo : M1, RER B, P
	Precision    string `json:"precision"` // seulement si le nom ne suffit pas : "Grand-Est" (TER)
	Trajet       string `json:"trajet"`    // un trajet de la ligne (onglets en liste)
	LigneRef     string `json:"ligne_ref"`
	Couleur      string `json:"couleur"`
	CouleurTexte string `json:"couleur_texte"`
}

// GET /api/lignes?reseau=idfm&onglet=metro[&q=21] : les lignes de l'onglet ;
// q (numéro cherché) est obligatoire pour les bus
func (a *API) lignes(w http.ResponseWriter, r *http.Request) {
	q := r.URL.Query()
	o, ok := onglet(q.Get("reseau"), q.Get("onglet"))
	if !ok {
		erreur(w, http.StatusBadRequest, "réseau ou onglet inconnu")
		return
	}
	trouvees, err := a.lignesDe(r.Context(), o, strings.TrimSpace(q.Get("q")))
	if err != nil {
		erreurPRIM(w, err)
		return
	}
	repondre(w, http.StatusOK, presenterLignes(trouvees))
}

// lignesDe : toutes les lignes des modes de l'onglet ; pour un onglet de
// recherche (bus), seulement celles qui ressemblent à q
func (a *API) lignesDe(ctx context.Context, o Onglet, q string) ([]idfm.Ligne, error) {
	if o.Recherche && q == "" {
		return nil, nil
	}
	var lignes []idfm.Ligne
	for _, mode := range o.modes {
		trouvees, err := a.lignesDuMode(ctx, o, mode, q)
		if err != nil {
			return nil, err
		}
		lignes = append(lignes, trouvees...)
	}
	return lignes, nil
}

func (a *API) lignesDuMode(ctx context.Context, o Onglet, mode, q string) ([]idfm.Ligne, error) {
	if o.Recherche {
		return a.catalogue.ChercherLignes(ctx, mode, q)
	}
	return a.catalogue.LignesDuMode(ctx, mode)
}

// presenterLignes : nom pour le porte-clé, triées "M2" avant "M14"
func presenterLignes(trouvees []idfm.Ligne) []Ligne {
	lignes := make([]Ligne, len(trouvees))
	for i, l := range trouvees {
		lignes[i] = Ligne{
			Ligne:        favoris.NomLigne(l.Mode, l.Code),
			Precision:    precision(l),
			Trajet:       l.Trajet,
			LigneRef:     l.Ref,
			Couleur:      l.Couleur,
			CouleurTexte: l.CouleurTexte,
		}
	}
	slices.SortStableFunc(lignes, func(x, y Ligne) int {
		return cmp.Or(cmp.Compare(len(x.Ligne), len(y.Ligne)), cmp.Compare(x.Ligne, y.Ligne),
			cmp.Compare(x.Precision, y.Precision), cmp.Compare(x.Trajet, y.Trajet))
	})
	return lignes
}

// precision : le nom complet sans le code, quand le code ne suffit pas à
// distinguer la ligne (dix lignes "TER" : "TER Normandie" → "Normandie").
// Les autres lignes n'en ont pas : leur nom est leur code ("1", "A", "21").
func precision(l idfm.Ligne) string {
	return strings.TrimSpace(strings.TrimPrefix(l.Nom, l.Code))
}
