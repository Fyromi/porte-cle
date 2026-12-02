package envoi

import (
	"errors"
	"testing"
	"time"

	"porte-cle/backend/internal/idfm"
)

func TestPanneBark(t *testing.T) {
	b := nouveauBanc(paris(8, 0))
	b.trains("SGL", 810, 820, 830)
	b.trains("Cergy", 815)
	b.bark.panne = errors.New("500")
	attendre(t, "bark en panne", b.cycle(8, 0), 0)
	if b.service.Etat().Bark.Depuis == nil {
		t.Error("panne de bark-server absente de l'état")
	}
	b.bark.panne = nil
	attendre(t, "bark revenu", b.cycle(8, 1), 2)
}

func TestPanneIDFM(t *testing.T) {
	b := nouveauBanc(paris(8, 0))
	b.trains("SGL", 810, 820, 830)
	b.cycle(8, 0)
	b.source.panne = errors.New("PRIM 500")
	b.cycle(8, 11)
	etat := b.service.Etat()
	// Heures connues gardées, sans le train parti à 08:10
	if etat.IDFM.Depuis == nil || len(etat.Favoris[0].Passages) != 2 || etat.Favoris[0].Passages[0] != "08:20" {
		t.Errorf("panne IDFM : %+v", etat)
	}
}

func TestStatut(t *testing.T) {
	b := nouveauBanc(paris(8, 0))
	b.source.panne = errors.New("PRIM 500")
	b.cycle(8, 0)
	if s := b.service.Etat().Statut; s != StatutOK {
		t.Errorf("panne passagère : %q", s)
	}
	b.cycleLe(paris(8, 0).Add(30 * time.Second))
	if s := b.service.Etat().Statut; s != StatutOK {
		t.Errorf("panne de 30 s : %q", s)
	}
	b.cycle(8, 1)
	if s := b.service.Etat().Statut; s != StatutPanneIDFM {
		t.Errorf("panne d'IDFM d'1 min : %q", s)
	}
}

// Jeton refusé : c'est notre accès, pas IDFM, qui est en cause
func TestStatutAccesIDFM(t *testing.T) {
	b := nouveauBanc(paris(8, 0))
	b.source.panne = idfm.ErreurHTTP{Code: 401}
	b.cycle(8, 0)
	b.cycle(8, 1)
	if s := b.service.Etat().Statut; s != StatutPanneInterne {
		t.Errorf("jeton refusé : %q", s)
	}
}

// Un refus isolé (PRIM 470) puis IDFM en panne : le refus ne
// reste pas affiché comme un souci de notre côté tant qu'IDFM est en panne
func TestStatutAccesIsole(t *testing.T) {
	b := nouveauBanc(paris(8, 0))
	b.source.panne = idfm.ErreurHTTP{Code: 470}
	b.cycle(8, 0)
	b.source.panne = errors.New("réponse PRIM illisible")
	b.cycleLe(paris(8, 0).Add(30 * time.Second))
	b.cycle(8, 1)
	b.cycleLe(paris(8, 1).Add(30 * time.Second))
	if s := b.service.Etat().Statut; s != StatutPanneIDFM {
		t.Errorf("refus isolé, puis panne d'IDFM : %q", s)
	}
}

func TestStatutNuit(t *testing.T) {
	b := nouveauBanc(paris(2, 0))
	b.cycle(2, 0)
	if s := b.service.Etat().Statut; s != StatutNuit {
		t.Errorf("nuit : %q", s)
	}
}
