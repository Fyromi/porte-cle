package api

import "net/http"

// memeSite refuse les requêtes qui modifient quelque chose quand elles
// viennent d'un autre site (une page piégée ne peut pas modifier la liste
// via le navigateur d'un visiteur).
func memeSite(suivant http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		if r.Method != http.MethodGet && r.Header.Get("Sec-Fetch-Site") == "cross-site" {
			erreur(w, http.StatusForbidden, "requête venant d'un autre site")
			return
		}
		suivant.ServeHTTP(w, r)
	})
}
