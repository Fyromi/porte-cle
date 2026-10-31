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

// Minute coupe l'heure à la minute (16:42:40 → 16:42), en heure de Paris.
// Couper plutôt qu'arrondir : le porte-clé affiche alors les minutes pleines
// restantes, comme IDFM, et n'annonce jamais un bus plus tard qu'il ne passe.
func Minute(t time.Time) time.Time {
	return t.Truncate(time.Minute).In(Paris)
}

// AVenir : un passage (déjà coupé à la minute) n'est parti qu'une fois sa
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
