package favoris

import "strings"

// Lettres accentuées et signes typographiques → ASCII. Petite table plutôt
// qu'une dépendance : les noms d'arrêts n'utilisent que le français.
var versASCII = strings.NewReplacer(
	"à", "a", "â", "a", "ä", "a", "á", "a", "ã", "a", "å", "a",
	"À", "A", "Â", "A", "Ä", "A", "Á", "A", "Ã", "A", "Å", "A",
	"ç", "c", "Ç", "C",
	"é", "e", "è", "e", "ê", "e", "ë", "e",
	"É", "E", "È", "E", "Ê", "E", "Ë", "E",
	"î", "i", "ï", "i", "í", "i", "ì", "i",
	"Î", "I", "Ï", "I", "Í", "I", "Ì", "I",
	"ô", "o", "ö", "o", "ó", "o", "ò", "o", "õ", "o",
	"Ô", "O", "Ö", "O", "Ó", "O", "Ò", "O", "Õ", "O",
	"ù", "u", "û", "u", "ü", "u", "ú", "u",
	"Ù", "U", "Û", "U", "Ü", "U", "Ú", "U",
	"ÿ", "y", "ý", "y", "Ÿ", "Y", "Ý", "Y",
	"ñ", "n", "Ñ", "N",
	"æ", "ae", "Æ", "AE", "œ", "oe", "Œ", "OE", "ß", "ss",
	"’", "'", "‘", "'", "«", "\"", "»", "\"", "“", "\"", "”", "\"",
	"–", "-", "—", "-", " ", " ",
)

// ASCII convertit un nom en ASCII (é → e…) et resserre les espaces ; ce que
// la table ne connaît pas est retiré : les polices du porte-clé n'ont que
// l'ASCII.
func ASCII(s string) string {
	s = versASCII.Replace(s)
	var b strings.Builder
	for _, r := range s {
		if r >= 0x20 && r < 0x7f {
			b.WriteRune(r)
		}
	}
	return strings.Join(strings.Fields(b.String()), " ")
}
