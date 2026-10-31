package envoi

import "time"

const (
	dureeCycle   = time.Minute     // un cycle par minute
	dureeJournee = 18 * time.Hour  // appels de 05:59 à minuit, rien la nuit
	delaiPing    = 5 * time.Minute // surveillance de bark-server (5.8)
)

// intervalle entre deux cycles : 60 s, allongé si le quota PRIM l'exige,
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
