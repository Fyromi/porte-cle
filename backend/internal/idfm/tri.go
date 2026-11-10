package idfm

import (
	"cmp"
	"slices"
	"time"

	"porte-cle/backend/internal/heure"
)

// Filtrer : les passages d'un favori (ses lignes vers un terminus), coupés à
// la minute (heure.Minute), à venir, triés et sans doublon (deux sources
// annoncent parfois le même train). Plusieurs lignes : IDFM découpe par
// exemple les TER d'une région en plusieurs lignes de même nom.
func Filtrer(passages []Passage, lignes []string, destinationRef string, maintenant time.Time) []time.Time {
	var heures []time.Time
	for _, p := range passages {
		h := heure.Minute(p.Heure)
		if slices.Contains(lignes, p.LigneRef) && p.DestinationRef == destinationRef && heure.AVenir(h, maintenant) {
			heures = append(heures, h)
		}
	}
	slices.SortFunc(heures, time.Time.Compare)
	return slices.CompactFunc(heures, time.Time.Equal)
}

// Destination : un terminus annoncé pour une ligne à un arrêt
type Destination struct {
	Ref      string
	Nom      string
	Passages int // passages à venir dans la réponse
}

// Destinations : les terminus réellement annoncés pour des lignes, du plus
// desservi au moins desservi. Ce sont les identifiants exacts que Filtrer
// utilisera ensuite. Un terminus servi par deux lignes n'apparaît qu'une
// fois.
func Destinations(passages []Passage, lignes []string, maintenant time.Time) []Destination {
	destinations := compter(passages, lignes, maintenant)
	slices.SortFunc(destinations, func(a, b Destination) int {
		return cmp.Or(b.Passages-a.Passages, cmp.Compare(a.Nom, b.Nom))
	})
	return destinations
}

// compter les passages à venir des lignes, par terminus
func compter(passages []Passage, lignes []string, maintenant time.Time) []Destination {
	var destinations []Destination
	place := map[string]int{} // terminus → place dans destinations
	for _, p := range passages {
		if !slices.Contains(lignes, p.LigneRef) || !heure.AVenir(heure.Minute(p.Heure), maintenant) {
			continue
		}
		if _, ok := place[p.DestinationRef]; !ok {
			place[p.DestinationRef] = len(destinations)
			destinations = append(destinations, Destination{Ref: p.DestinationRef, Nom: p.Destination})
		}
		destinations[place[p.DestinationRef]].Passages++
	}
	return destinations
}
