package envoi

import "time"

// Statut résumé pour le frontend : il n'affiche un panneau d'information que
// si le statut n'est pas « ok »
const (
	StatutOK           = "ok"
	StatutNuit         = "nuit"          // en pause jusqu'à 05:59
	StatutPanneIDFM    = "panne_idfm"    // le service d'IDFM est en panne
	StatutPanneInterne = "panne_interne" // NAS, bark-server, accès à IDFM : à nous de corriger
)

// delaiAlerte : une panne passagère (une réponse IDFM ratée, un 500 de
// bark-server) ne s'affiche pas ; elle devient un problème au bout d'1 min,
// soit 3 échecs de suite à un cycle de 30 s. Un service arrêté (bark-server,
// IDFM) se voit donc en moins de 2 min.
const delaiAlerte = time.Minute

// statut : une panne interne d'abord (à corriger, même la nuit), puis la
// nuit (plus aucun appel à IDFM : sa panne n'évolue plus), puis IDFM
func (s *Service) statut(maintenant time.Time) string {
	switch {
	case s.pannes.internes(maintenant, delaiAlerte):
		return StatutPanneInterne
	case EstLaNuit(maintenant):
		return StatutNuit
	case s.pannes.idfm.dure(maintenant, delaiAlerte):
		return StatutPanneIDFM
	}
	return StatutOK
}
