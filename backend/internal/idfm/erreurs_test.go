package idfm

import (
	"errors"
	"fmt"
	"testing"
)

var casIndisponible = map[string]struct {
	err     error
	attendu bool
}{
	"service en panne": {ErreurHTTP{Code: 503}, true},
	"injoignable":      {errors.New("délai dépassé"), true},
	"enveloppée":       {fmt.Errorf("arrêt X : %w", ErreurHTTP{Code: 500}), true},
	"jeton refusé":     {ErreurHTTP{Code: 401}, false},
	"quota dépassé":    {ErreurHTTP{Code: 429}, false},
	"identifiant":      {ErreurRef("x"), false},
}

func TestIndisponible(t *testing.T) {
	for nom, c := range casIndisponible {
		if got := Indisponible(c.err); got != c.attendu {
			t.Errorf("%s : %v, attendu %v", nom, got, c.attendu)
		}
	}
}
