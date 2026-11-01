// Package envoi décide quand envoyer chaque favori au porte-clé et l'envoie.
// Le porte-clé décompte seul : il n'a besoin d'un message
// que quand les heures changent.
package envoi

import (
	"time"

	"porte-cle/backend/internal/heure"
)

const (
	// ecartMin : au plus un envoi par minute et par favori
	ecartMin = time.Minute
	// ecartPlace : au moins 30 s entre deux messages sur une même place (même
	// id Bark "horaires-i"), même pour une nouvelle liste ou une
	// synchronisation : le porte-clé doit avoir lu une notification
	// avant qu'iOS la remplace
	ecartPlace = 30 * time.Second
	// delaiControle : rien envoyé depuis 5 min → message de contrôle. Le
	// porte-clé affiche un nuage barré après 7 min sans message.
	delaiControle = 5 * time.Minute
	// reprise : fin de la nuit du serveur (05:59), 1 min avant celle du
	// porte-clé (06:00), pour qu'il ait des horaires frais à son réveil
	reprise = 5*60 + 59
)

// EstLaNuit : 00:00 → 05:58, ni appel aux API ni envoi
func EstLaNuit(t time.Time) bool {
	return heure.HHMM(t) < reprise
}

// raison de renvoyer un favori, "" si rien de nouveau.
// envoyes : passages du dernier message ; actuels : passages connus
// maintenant (API), à venir, triés, arrondis à la minute.
func raison(envoyes, actuels []time.Time, maintenant time.Time) string {
	restants := aVenir(envoyes, maintenant)
	switch {
	case nombreChange(restants, actuels):
		return "passage supprimé ou ajouté"
	case premiersBougent(restants, actuels):
		return "passage décalé"
	case len(restants) <= 2 && len(actuels) > len(restants):
		return "plus que 2 passages"
	}
	return ""
}

// premiersBougent : un des 2 prochains passages a changé. Les heures sont à
// la minute : toute différence fait au moins 1 min.
func premiersBougent(restants, actuels []time.Time) bool {
	for k := range min(2, len(restants), len(actuels)) {
		if !restants[k].Equal(actuels[k]) {
			return true
		}
	}
	return false
}

// nombreChange : il n'y a plus le même nombre de passages jusqu'au dernier
// envoyé : un train a été supprimé, ou un nouveau arrive avant.
// Les décalages des trains suivants ne comptent pas (seuls les 2 premiers
// déclenchent un envoi quand ils bougent), sauf le dernier envoyé s'il est
// retardé : il sort de la fenêtre, d'où un envoi de plus.
func nombreChange(restants, actuels []time.Time) bool {
	if len(restants) == 0 {
		return false // cas « plus que 2 passages » (raison)
	}
	limite := restants[len(restants)-1]
	n := 0
	for _, t := range actuels {
		if !t.After(limite) {
			n++
		}
	}
	return n != len(restants)
}

// aVenir : les passages pas encore partis
func aVenir(passages []time.Time, maintenant time.Time) []time.Time {
	var restants []time.Time
	for _, t := range passages {
		if heure.AVenir(t, maintenant) {
			restants = append(restants, t)
		}
	}
	return restants
}
