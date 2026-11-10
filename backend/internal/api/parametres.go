package api

import (
	"net/url"
	"strings"
)

// lignesDemandees : le paramètre "ligne_refs", une ou plusieurs lignes
// séparées par des virgules (les identifiants n'en contiennent pas)
func lignesDemandees(q url.Values) []string {
	var lignes []string
	for _, ref := range strings.Split(q.Get("ligne_refs"), ",") {
		if ref = strings.TrimSpace(ref); ref != "" {
			lignes = append(lignes, ref)
		}
	}
	return lignes
}
