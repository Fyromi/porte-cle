package api

import (
	"net/http"
	"time"

	"porte-cle/backend/internal/favoris"
	"porte-cle/backend/internal/idfm"
)

// Direction proposée au frontend
type Direction struct {
	Direction      string `json:"direction"` // nom pour le porte-clé : ASCII, raccourci, modifiable
	Nom            string `json:"nom"`       // nom complet du terminus
	DestinationRef string `json:"destination_ref"`
	Passages       int    `json:"passages"` // trains annoncés dans les prochaines heures
}

// GET /api/directions?arret_ref=...&ligne_ref=... : les terminus réellement
// annoncés par le temps réel pour cette ligne à cet arrêt. Liste vide : aucun
// train annoncé (nuit, ou arrêt non couvert par le temps réel).
func (a *API) directions(w http.ResponseWriter, r *http.Request) {
	q := r.URL.Query()
	passages, err := a.catalogue.Passages(r.Context(), q.Get("arret_ref"))
	if err != nil {
		erreurPRIM(w, err)
		return
	}
	trouvees := idfm.Destinations(passages, q.Get("ligne_ref"), time.Now())
	directions := make([]Direction, len(trouvees))
	for i, d := range trouvees {
		directions[i] = Direction{
			Direction:      favoris.Proposer(d.Nom, favoris.MaxDirection),
			Nom:            d.Nom,
			DestinationRef: d.Ref,
			Passages:       d.Passages,
		}
	}
	repondre(w, http.StatusOK, directions)
}
