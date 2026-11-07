package envoi

import (
	"sync"
	"time"

	"porte-cle/backend/internal/heure"
)

// Etat : ce que montre GET /api/etat. Le frontend n'en lit
// que Statut ; le détail sert au diagnostic (curl, journaux).
type Etat struct {
	Heure        time.Time    `json:"heure"`
	Statut       string       `json:"statut"`
	DernierEnvoi *time.Time   `json:"dernier_envoi"`
	Intervalle   int          `json:"intervalle_s"`
	Requetes     int          `json:"requetes_jour"` // requêtes PRIM prévues par jour
	Quota        int          `json:"quota_jour"`
	NAS          EtatPanne    `json:"nas"`
	IDFM         EtatPanne    `json:"idfm"`
	AccesIDFM    EtatPanne    `json:"acces_idfm"` // jeton refusé, quota dépassé
	Bark         EtatPanne    `json:"bark"`
	Favoris      []EtatFavori `json:"favoris"`
}

// EtatPanne : Depuis est renseigné tant que la panne dure
type EtatPanne struct {
	Depuis   *time.Time `json:"depuis"`
	Derniere *Erreur    `json:"derniere_erreur"`
}

// instantane : la dernière copie de l'état, que l'API lit pendant que la
// boucle travaille
type instantane struct {
	mu   sync.Mutex
	etat Etat
}

// Etat : copie de l'état publié après le dernier cycle
func (s *Service) Etat() Etat {
	s.etat.mu.Lock()
	defer s.etat.mu.Unlock()
	return s.etat.etat
}

// publier une copie neuve de l'état
func (s *Service) publier(maintenant time.Time) {
	e := Etat{
		Heure:        maintenant.In(heure.Paris),
		Statut:       s.statut(maintenant),
		DernierEnvoi: date(s.dernierEnvoi),
		Intervalle:   int(s.intervalle().Seconds()),
		Requetes:     s.requetesParJour(),
		Quota:        s.QuotaJour,
		NAS:          s.pannes.nas.etat(),
		IDFM:         s.pannes.idfm.etat(),
		AccesIDFM:    s.pannes.accesIDFM.etat(),
		Bark:         s.pannes.bark.etat(),
		Favoris:      s.etatsFavoris(),
	}
	s.etat.mu.Lock()
	s.etat.etat = e
	s.etat.mu.Unlock()
}

func (p panne) etat() EtatPanne {
	return EtatPanne{Depuis: date(p.depuis), Derniere: p.derniere}
}

// date : nil (null en JSON) pour une heure jamais renseignée, sinon en heure de Paris
func date(t time.Time) *time.Time {
	if t.IsZero() {
		return nil
	}
	t = t.In(heure.Paris)
	return &t
}
