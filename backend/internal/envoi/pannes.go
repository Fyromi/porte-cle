package envoi

import "time"

// panne : suivi d'une panne (NAS, IDFM, accès à IDFM, bark-server)
type panne struct {
	depuis   time.Time // début de la panne en cours, zéro si tout va bien
	derniere *Erreur   // dernière erreur vue, gardée pour l'historique
}

// pannes des services dont dépend le backend. idfm : le service d'IDFM est
// en panne ; accesIDFM : notre accès est refusé (jeton, quota), à corriger
// de notre côté.
type pannes struct {
	nas, idfm, accesIDFM, bark panne
}

// Erreur datée
type Erreur struct {
	Heure   time.Time `json:"heure"`
	Message string    `json:"message"`
}

func (p *panne) noter(t time.Time, err error) {
	if p.depuis.IsZero() {
		p.depuis = t
	}
	p.derniere = &Erreur{Heure: t, Message: err.Error()}
}

func (p *panne) effacer() {
	p.depuis = time.Time{}
}

// dure : en panne depuis au moins d
func (p panne) dure(maintenant time.Time, d time.Duration) bool {
	return !p.depuis.IsZero() && maintenant.Sub(p.depuis) >= d
}

// internes : une panne de notre côté (NAS, bark-server, accès à IDFM) dure
// depuis au moins d
func (p pannes) internes(maintenant time.Time, d time.Duration) bool {
	return p.nas.dure(maintenant, d) || p.accesIDFM.dure(maintenant, d) || p.bark.dure(maintenant, d)
}
