// Package pc3 fabrique les messages lus par le porte-clé (format PC3, une
// notification par favori).
package pc3

import (
	"fmt"
	"strings"
	"time"

	"porte-cle/backend/internal/heure"
)

const (
	// MaxLongueur : iOS coupe le texte d'une notification vers 256
	// caractères, le porte-clé en lit 255 au plus
	MaxLongueur = 250
	// MaxPassages : places réservées par favori dans le porte-clé
	MaxPassages = 6
	// MaxTotal : nombre de favoris que le porte-clé sait ranger
	MaxTotal = 25
)

// Message : un favori, sa place dans la liste et ses prochains passages
type Message struct {
	Envoi           time.Time // heure d'envoi : le porte-clé recale son horloge dessus
	Position, Total int       // favori Position (1 à Total) d'une liste de Total
	Ligne           string
	Arret           string
	Direction       string
	Passages        []time.Time // triés, arrondis à la minute ; seuls les 6 premiers partent
}

// Texte : "PC3;HH:MM:SS;i/n;ligne|arret|direction|HH:MM,HH:MM,..."
// Les champs affichés ont déjà été validés (paquet favoris).
func (m Message) Texte() (string, error) {
	if m.Total < 1 || m.Total > MaxTotal || m.Position < 1 || m.Position > m.Total {
		return "", fmt.Errorf("place %d/%d invalide", m.Position, m.Total)
	}
	texte := fmt.Sprintf("PC3;%s;%d/%d;%s|%s|%s|%s",
		m.Envoi.In(heure.Paris).Format("15:04:05"),
		m.Position, m.Total, m.Ligne, m.Arret, m.Direction, m.passages())
	if len(texte) > MaxLongueur {
		return "", fmt.Errorf("message de %d caractères, %d au plus", len(texte), MaxLongueur)
	}
	return texte, nil
}

// passages : "HH:MM,HH:MM,..." (6 au plus), ou "-" si aucun
func (m Message) passages() string {
	if len(m.Passages) == 0 {
		return "-"
	}
	n := min(len(m.Passages), MaxPassages)
	heures := make([]string, n)
	for i, t := range m.Passages[:n] {
		heures[i] = t.In(heure.Paris).Format("15:04")
	}
	return strings.Join(heures, ",")
}

// TexteVide : "PC3;HH:MM:SS;0/0", rien après. La liste est vide : le
// porte-clé efface tous ses favoris (« Aucun panneau a afficher »).
func TexteVide(envoi time.Time) string {
	return fmt.Sprintf("PC3;%s;0/0", envoi.In(heure.Paris).Format("15:04:05"))
}
