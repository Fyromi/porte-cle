package api

import "net/http"

// GET /api/etat : le frontend n'en lit que le statut ; le détail sert au
// diagnostic (curl)
func (a *API) etat(w http.ResponseWriter, _ *http.Request) {
	repondre(w, http.StatusOK, a.boucle.Etat())
}

// POST /api/envoyer : renvoie tous les favoris (bouton Synchroniser de la
// page, après un redémarrage du porte-clé)
func (a *API) envoyer(w http.ResponseWriter, _ *http.Request) {
	a.boucle.ToutEnvoyer()
	repondre(w, http.StatusAccepted, map[string]string{"message": "envoi demandé"})
}
