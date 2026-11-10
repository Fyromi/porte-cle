package api

import (
	"context"
	"net/http"
	"strings"

	"porte-cle/backend/internal/idfm"
)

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
