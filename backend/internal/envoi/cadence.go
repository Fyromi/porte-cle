package envoi

import "time"

const (
	dureeCycle   = 30 * time.Second // prévisions plus fraîches
	dureeJournee = 18 * time.Hour   // appels de 05:59 à minuit, rien la nuit
	delaiPing    = 30 * time.Second // surveillance de bark-server : appel local, sans coût
)

// intervalle entre deux cycles : 30 s, allongé si le quota PRIM l'exige,
// pour rester à 90 % : 18 h d'appels par jour × arrêts distincts
func (s *Service) intervalle() time.Duration {
	arrets := len(s.arrets())
	if arrets == 0 || s.QuotaJour <= 0 {
		return dureeCycle
	}
	besoin := time.Duration(float64(dureeJournee) * float64(arrets) / (0.9 * float64(s.QuotaJour)))
	return max(dureeCycle, besoin)
}

// requetesParJour : requêtes PRIM prévues, pour l'état
func (s *Service) requetesParJour() int {
	return len(s.arrets()) * int(dureeJournee/s.intervalle())
}
