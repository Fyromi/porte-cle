package envoi

import (
	"time"

	"porte-cle/backend/internal/heure"
)

// EtatFavori : un favori vu par le service
type EtatFavori struct {
	Position  int        `json:"position"`
	Ligne     string     `json:"ligne"`
	Arret     string     `json:"arret"`
	Direction string     `json:"direction"`
	Passages  []string   `json:"passages"`        // HH:MM, connus maintenant
	MajA      *time.Time `json:"maj"`             // dernière réponse de l'API
	Message   string     `json:"dernier_message"` // dernier message PC3 envoyé
	EnvoyeA   *time.Time `json:"envoye"`
	Attente   string     `json:"en_attente"` // raison d'un envoi à faire
}

func (s *Service) etatsFavoris() []EtatFavori {
	etats := make([]EtatFavori, len(s.suivis))
	for i, sv := range s.suivis {
		etats[i] = sv.etat(i + 1)
	}
	return etats
}

func (sv *suivi) etat(position int) EtatFavori {
	passages := make([]string, len(sv.actuels))
	for k, t := range sv.actuels {
		passages[k] = t.In(heure.Paris).Format("15:04")
	}
	return EtatFavori{
		Position:  position,
		Ligne:     sv.favori.Ligne,
		Arret:     sv.favori.Arret,
		Direction: sv.favori.Direction,
		Passages:  passages,
		MajA:      date(sv.majA),
		Message:   sv.message,
		EnvoyeA:   date(sv.envoyeA),
		Attente:   sv.attente,
	}
}
