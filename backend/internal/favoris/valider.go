package favoris

import (
	"errors"
	"fmt"
	"slices"
	"strings"
)

// Normaliser convertit en ASCII les champs affichés, avant la validation
// (les noms des référentiels ont des accents), et l'ancien format d'une
// seule ligne en liste de lignes.
func (l *Liste) Normaliser() {
	for i := range l.Favoris {
		f := &l.Favoris[i]
		f.Ville = ASCII(f.Ville)
		f.Ligne = ASCII(f.Ligne)
		f.Arret = ASCII(f.Arret)
		f.Direction = ASCII(f.Direction)
		if f.AncienneLigneRef != "" && len(f.LigneRefs) == 0 {
			f.LigneRefs = []string{f.AncienneLigneRef}
		}
		f.AncienneLigneRef = ""
	}
}

// Valider applique les contraintes du porte-clé. Le
// message d'erreur s'affiche tel quel dans le frontend.
func (l Liste) Valider() error {
	if len(l.Favoris) > MaxFavoris {
		return fmt.Errorf("%d favoris : %d au plus", len(l.Favoris), MaxFavoris)
	}
	vus := map[string]int{}
	for i, f := range l.Favoris {
		if err := f.valider(); err != nil {
			return fmt.Errorf("favori %d : %w", i+1, err)
		}
		if j, ok := vus[f.Cle()]; ok {
			return fmt.Errorf("les favoris %d et %d sont identiques", j+1, i+1)
		}
		vus[f.Cle()] = i
	}
	return nil
}

func (f Favori) valider() error {
	if f.Source != SourceIDFM {
		return fmt.Errorf("réseau %q inconnu", f.Source)
	}
	if f.ArretRef == "" || len(f.LigneRefs) == 0 || slices.Contains(f.LigneRefs, "") || f.DestinationRef == "" {
		return errors.New("arrêt, ligne ou direction manquant")
	}
	if !estCouleur(f.Couleur) || !estCouleur(f.CouleurTexte) {
		return errors.New("couleur de ligne invalide")
	}
	return errors.Join(
		validerAffiche("ligne", f.Ligne, MaxLigne),
		validerAffiche("arrêt", f.Arret, MaxArret),
		validerAffiche("direction", f.Direction, MaxDirection),
	)
}

// validerAffiche : un nom affiché par le porte-clé, en ASCII, sans les
// séparateurs du format PC3
func validerAffiche(nom, valeur string, max int) error {
	switch {
	case valeur == "":
		return fmt.Errorf("%s vide", nom)
	case len(valeur) > max:
		return fmt.Errorf("%s « %s » trop long : %d caractères au plus", nom, valeur, max)
	case strings.ContainsAny(valeur, "|;,"):
		return fmt.Errorf("%s « %s » : les caractères | ; , sont interdits", nom, valeur)
	case ASCII(valeur) != valeur:
		return fmt.Errorf("%s « %s » : caractères spéciaux interdits", nom, valeur)
	}
	return nil
}

// estCouleur : vide, ou six chiffres hexadécimaux ("EB2132"), comme Navitia.
// Le frontend la met dans un style CSS : rien d'autre n'y entre.
func estCouleur(c string) bool {
	if c == "" {
		return true
	}
	if len(c) != 6 {
		return false
	}
	for _, r := range c {
		if !strings.ContainsRune("0123456789abcdefABCDEF", r) {
			return false
		}
	}
	return true
}
