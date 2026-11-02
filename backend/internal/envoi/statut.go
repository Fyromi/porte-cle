package envoi

import "time"

// Statut résumé pour le frontend, qui ne montre qu'une pastille
const (
	StatutOK       = "ok"
	StatutNuit     = "nuit"
	StatutProbleme = "probleme"
	StatutTest     = "test" // simulation : rien n'est envoyé
)

// delaiAlerte : une panne passagère (une réponse IDFM ratée, un 500 de
// bark-server) ne s'affiche pas ; elle devient un problème au bout d'1 min,
// soit 3 échecs de suite à un cycle de 30 s. Un service arrêté (bark-server,
// IDFM) se voit donc en moins de 2 min.
const delaiAlerte = time.Minute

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
