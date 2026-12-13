// Package favoris gère la liste des favoris (favoris.json) : le modèle, sa
// validation, la conversion des noms en ASCII et l'écriture sur le disque.
package favoris

// Limites imposées par le porte-clé (mémoire réservée à l'avance, polices de
// l'écran, format PC3).
const (
	MaxFavoris   = 25 // la mémoire du porte-clé est réservée pour 25 panneaux
	MaxLigne     = 6  // « RER A », « M14 » : ça tient dans le logo
	MaxArret     = 24 // la largeur de l'écran en petite police
	MaxDirection = 24 // pareil que l'arrêt
)

// SourceIDFM : temps réel d'Île-de-France Mobilités (PRIM)
const SourceIDFM = "idfm"

// Favori : une ligne, à un arrêt, vers un vrai terminus. Ligne, Arret et
// Direction sont affichés par le porte-clé ; les *_ref servent à trier la
// réponse temps réel ; Ville et les couleurs ne servent qu'à la page. Une
// « ligne » peut regrouper plusieurs lignes IDFM de même nom (les TER d'une
// région) : LigneRefs les liste toutes.
type Favori struct {
	Ville        string `json:"ville"`
	Couleur      string `json:"couleur,omitempty"`       // couleur de la ligne : "EB2132"
	CouleurTexte string `json:"couleur_texte,omitempty"` // couleur du texte sur cette couleur

	Ligne     string `json:"ligne"`
	Arret     string `json:"arret"`
	Direction string `json:"direction"`
	Source    string `json:"source"`

	ArretRef       string   `json:"arret_ref"`
	LigneRefs      []string `json:"ligne_refs"`
	DestinationRef string   `json:"destination_ref"`

	// Ancien format (une seule ligne) : lu, puis converti
	// en LigneRefs par Normaliser ; jamais réécrit
	AncienneLigneRef string `json:"ligne_ref,omitempty"`
}

// Liste : le contenu de favoris.json. L'ordre est celui des boutons du porte-clé.
type Liste struct {
	Favoris []Favori `json:"favoris"`
}

// Cle identifie un favori comme le fait le porte-clé (ligne, arrêt,
// direction) : deux favoris de même clé seraient confondus.
func (f Favori) Cle() string {
	return f.Ligne + "|" + f.Arret + "|" + f.Direction
}
