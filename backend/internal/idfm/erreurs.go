package idfm

import "fmt"

// ErreurHTTP : PRIM a répondu autre chose que 200
type ErreurHTTP struct {
	Code int
}

func (e ErreurHTTP) Error() string {
	switch {
	case e.Code == 401 || e.Code == 403:
		return fmt.Sprintf("PRIM %d : jeton refusé", e.Code)
	case e.Code == 404:
		return "PRIM 404 : requête inconnue"
	case e.Code == 429:
		return "PRIM 429 : quota dépassé"
	case e.Code >= 500:
		return fmt.Sprintf("PRIM %d : service indisponible", e.Code)
	}
	return fmt.Sprintf("PRIM %d", e.Code)
}

// ErreurRef : identifiant d'arrêt ou de ligne mal formé (vient du frontend)
type ErreurRef string

func (e ErreurRef) Error() string {
	return "identifiant inconnu : " + string(e)
}
