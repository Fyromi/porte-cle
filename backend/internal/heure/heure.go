// Package heure : l'heure de Paris, la seule que comprend le porte-clé.
package heure

import (
	"time"
	_ "time/tzdata" // l'image distroless n'a pas de base de fuseaux horaires
)

// Paris : fuseau Europe/Paris (heure d'été comprise)
var Paris = charger()

func charger() *time.Location {
	loc, err := time.LoadLocation("Europe/Paris")
	if err != nil {
		panic(err) // impossible : la base est embarquée par time/tzdata
	}
	return loc
}

// Minute arrondit à la minute la plus proche, en heure de Paris
func Minute(t time.Time) time.Time {
	return t.Round(time.Minute).In(Paris)
}

// AVenir : un passage (déjà arrondi à la minute) n'est parti qu'une fois sa
// minute écoulée. La même règle sert pour les passages reçus de l'API et
// pour ceux déjà envoyés.
func AVenir(passage, maintenant time.Time) bool {
	return !passage.Before(maintenant.Truncate(time.Minute))
}

// HHMM : heure de Paris en minutes depuis minuit (13:45 → 825)
func HHMM(t time.Time) int {
	t = t.In(Paris)
	return t.Hour()*60 + t.Minute()
}
