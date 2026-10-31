package envoi

import "time"

// Statut résumé pour le frontend, qui ne montre qu'une pastille
const (
	StatutOK       = "ok"
	StatutNuit     = "nuit"
	StatutProbleme = "probleme"
	StatutTest     = "test" // simulation : rien n'est envoyé
)

// delaiAlerte : une panne passagère (une réponse IDFM ratée) ne s'affiche
// pas ; elle devient un problème au bout de 5 min
const delaiAlerte = 5 * time.Minute

func (s *Service) statut(maintenant time.Time) string {
	switch {
	case s.pannes.durent(maintenant, delaiAlerte):
		return StatutProbleme
	case EstLaNuit(maintenant):
		return StatutNuit
	case s.Simulation:
		return StatutTest
	}
	return StatutOK
}
