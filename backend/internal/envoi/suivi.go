package envoi

import (
	"slices"
	"strings"
	"time"

	"porte-cle/backend/internal/favoris"
	"porte-cle/backend/internal/pc3"
)

// suivi : ce que le service sait d'un favori. Le dernier envoi est gardé en
// mémoire seulement : au démarrage, tous les favoris sont renvoyés.
type suivi struct {
	favori favoris.Favori

	actuels []time.Time // derniers passages connus (API), à venir
	majA    time.Time   // dernière réponse de l'API pour son arrêt

	envoyes []time.Time // passages du dernier message envoyé
	envoyeA time.Time   // cycle du dernier envoi réussi
	message string      // dernier message envoyé

	attente  string // raison d'un envoi à faire, "" si rien
	immediat bool   // envoi demandé depuis la page : sans attendre la minute
}

// identite : un favori dont la ligne, l'arrêt, le terminus ou les noms
// affichés changent est un autre favori (son état repart de zéro)
func identite(f favoris.Favori) string {
	return f.Cle() + "|" + f.ArretRef + "|" + strings.Join(f.LigneRefs, ",") + "|" + f.DestinationRef
}

// pret : un envoi est à faire et la minute depuis le dernier est écoulée
func (s *suivi) pret(maintenant time.Time) bool {
	if s.attente == "" {
		return false
	}
	return s.immediat || maintenant.Sub(s.envoyeA) >= ecartMin
}

// message PC3 du favori, place i (0 à n-1) d'une liste de n
func (s *suivi) pc3(i, n int, envoi time.Time) pc3.Message {
	return pc3.Message{
		Envoi:     envoi,
		Position:  i + 1,
		Total:     n,
		Ligne:     s.favori.Ligne,
		Arret:     s.favori.Arret,
		Direction: s.favori.Direction,
		Passages:  s.prochains(),
	}
}

// prochains : les passages qui partent dans le message (6 au plus)
func (s *suivi) prochains() []time.Time {
	return s.actuels[:min(len(s.actuels), pc3.MaxPassages)]
}

// envoye : note un envoi réussi
func (s *suivi) envoye(cycle time.Time, message string) {
	s.envoyes = slices.Clone(s.prochains())
	s.envoyeA = cycle
	s.message = message
	s.attente = ""
	s.immediat = false
}
