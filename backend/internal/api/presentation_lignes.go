package api

import (
	"cmp"
	"slices"
	"strings"

	"porte-cle/backend/internal/favoris"
	"porte-cle/backend/internal/idfm"
)

// Ligne proposée au frontend. Une ligne peut regrouper plusieurs lignes IDFM
// de même nom : les TER d'une région (« TER Normandie ») sont découpés par
// IDFM en plusieurs lignes, choisies ensemble.
type Ligne struct {
	Ligne        string   `json:"ligne"`     // nom qui donne le bon logo : M1, RER B, P, TER
	Precision    string   `json:"precision"` // seulement si le nom ne suffit pas : "Normandie" (TER)
	LigneRefs    []string `json:"ligne_refs"`
	Couleur      string   `json:"couleur"`
	CouleurTexte string   `json:"couleur_texte"`
}

// presenterLignes : nom pour le porte-clé, lignes de même nom regroupées,
// triées "M2" avant "M14"
func presenterLignes(trouvees []idfm.Ligne) []Ligne {
	lignes := regrouper(trouvees)
	slices.SortStableFunc(lignes, func(x, y Ligne) int {
		return cmp.Or(cmp.Compare(len(x.Ligne), len(y.Ligne)), cmp.Compare(x.Ligne, y.Ligne),
			cmp.Compare(x.Precision, y.Precision))
	})
	return lignes
}

// regrouper les lignes de même nom (couleur et orthographe de la première)
func regrouper(trouvees []idfm.Ligne) []Ligne {
	lignes := []Ligne{}       // [] plutôt que null en JSON
	place := map[string]int{} // nom → place dans lignes
	for _, l := range trouvees {
		p := Ligne{Ligne: favoris.NomLigne(l.Mode, l.Code), Precision: precision(l)}
		cle := cleRegroupement(p)
		if i, ok := place[cle]; ok {
			lignes[i].LigneRefs = append(lignes[i].LigneRefs, l.Ref)
			continue
		}
		p.LigneRefs, p.Couleur, p.CouleurTexte = []string{l.Ref}, l.Couleur, l.CouleurTexte
		place[cle] = len(lignes)
		lignes = append(lignes, p)
	}
	return lignes
}

// cleRegroupement : le nom, sans espaces, tirets ni majuscules (IDFM écrit
// « Centre - Val de Loire » et « Centre - Val-de-Loire »)
func cleRegroupement(l Ligne) string {
	nom := strings.ToLower(l.Ligne + l.Precision)
	return strings.NewReplacer(" ", "", "-", "").Replace(nom)
}

// precision : le nom complet sans le code, quand le code ne suffit pas à
// distinguer la ligne (« TER Normandie » → « Normandie »). Les autres lignes
// n'en ont pas : leur nom est leur code ("1", "A", "21").
func precision(l idfm.Ligne) string {
	return strings.TrimSpace(strings.TrimPrefix(l.Nom, l.Code))
}
