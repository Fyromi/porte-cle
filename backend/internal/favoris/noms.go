package favoris

import "strings"

// Abréviations essayées dans l'ordre, seulement si le nom est trop long
var abreviations = strings.NewReplacer(
	"Charles de Gaulle", "CDG",
	"Saint-", "St-",
	"Sainte-", "Ste-",
	"Saint ", "St ",
	"Sainte ", "Ste ",
	" - ", "-",
)

// sansSeparateurs : les séparateurs du format PC3 deviennent des espaces
var sansSeparateurs = strings.NewReplacer("|", " ", ";", " ", ",", " ")

// Proposer prépare un nom venant d'une API pour le porte-clé : ASCII, sans
// les séparateurs du format PC3, raccourci à max caractères s'il dépasse.
// Le frontend le propose ; on peut le modifier ensuite.
func Proposer(nom string, max int) string {
	s := ASCII(sansSeparateurs.Replace(nom))
	if len(s) <= max {
		return s
	}
	// Les précisions entre parenthèses ("(Terminal 2)") partent en premier
	if avant, _, ok := strings.Cut(s, " ("); ok && avant != "" {
		s = avant
	}
	if len(s) > max {
		s = abreviations.Replace(s)
	}
	return couper(s, max)
}

// couper au besoin, terminé par un point, comme le fait le porte-clé
func couper(s string, max int) string {
	if len(s) <= max {
		return s
	}
	return strings.TrimRight(s[:max-1], " -'") + "."
}

// NomLigne : le nom de ligne qui donne le bon logo sur le porte-clé (mode et
// code de Navitia). "M1" → rond noir, "RER A" → cercle, le reste → rectangle.
func NomLigne(mode, code string) string {
	switch mode {
	case "Metro":
		return Proposer("M"+code, MaxLigne)
	case "RapidTransit":
		return Proposer("RER "+code, MaxLigne)
	}
	return Proposer(code, MaxLigne)
}
