package idfm

import (
	"context"
	"net/url"
	"slices"
	"strings"
)

// cheminNavitia : API "Calculateur – Accès générique (v2)", appelée seulement
// quand on choisit un favori
const cheminNavitia = "/v2/navitia"

// Ligne de transport, telle que la décrit Navitia
type Ligne struct {
	Ref          string // au format du temps réel : STIF:Line::C01742:
	Mode         string // "Metro", "RapidTransit", "LocalTrain", "Bus"…
	Code         string // "1", "A", "P", "T3a", "TER"…
	Nom          string // "TER Grand-Est", "21"…
	Trajet       string // un trajet de la ligne ("Dreux - Gare Montparnasse") : distingue des lignes de même nom
	Couleur      string // "EB2132"
	CouleurTexte string
}

// ligneNavitia : une ligne dans les réponses Navitia
type ligneNavitia struct {
	ID             string `json:"id"`
	Code           string `json:"code"`
	Name           string `json:"name"`
	Color          string `json:"color"`
	TextColor      string `json:"text_color"`
	CommercialMode struct {
		ID string `json:"id"`
	} `json:"commercial_mode"`
	Routes []struct {
		Name string `json:"name"`
	} `json:"routes"` // seulement avec depth=1
}

// LignesDuMode : toutes les lignes d'un mode ("Metro", "RapidTransit"…).
// À éviter pour les bus : près de 2 000 lignes (ChercherLignes).
func (c *Client) LignesDuMode(ctx context.Context, mode string) ([]Ligne, error) {
	var rep struct {
		Lines []ligneNavitia `json:"lines"`
	}
	chemin := cheminNavitia + "/commercial_modes/" + url.PathEscape("commercial_mode:"+mode) + "/lines"
	// depth=1 : avec les trajets de chaque ligne
	if err := c.get(ctx, chemin, url.Values{"count": {"1000"}, "depth": {"1"}}, &rep); err != nil {
		return nil, err
	}
	var lignes []Ligne
	for _, l := range rep.Lines {
		if ligne, ok := l.ligne(); ok {
			lignes = append(lignes, ligne)
		}
	}
	return lignes, nil
}

// ChercherLignes : les lignes d'un mode dont le nom ressemble à q ("21")
func (c *Client) ChercherLignes(ctx context.Context, mode, q string) ([]Ligne, error) {
	var rep struct {
		PtObjects []struct {
			Line ligneNavitia `json:"line"`
		} `json:"pt_objects"`
	}
	params := url.Values{"q": {q}, "type[]": {"line"}, "count": {"30"}, "depth": {"0"}}
	if err := c.get(ctx, cheminNavitia+"/pt_objects", params, &rep); err != nil {
		return nil, err
	}
	var lignes []Ligne
	for _, o := range rep.PtObjects {
		if ligne, ok := o.Line.ligne(); ok && ligne.Mode == mode {
			lignes = append(lignes, ligne)
		}
	}
	return lignes, nil
}

// ligne : faux si l'identifiant n'a pas la forme attendue
func (l ligneNavitia) ligne() (Ligne, bool) {
	ref, ok := LigneSIRI(l.ID)
	mode, _ := strings.CutPrefix(l.CommercialMode.ID, "commercial_mode:")
	return Ligne{Ref: ref, Mode: mode, Code: l.Code, Nom: l.Name, Trajet: l.trajet(),
		Couleur: l.Color, CouleurTexte: l.TextColor}, ok
}

// trajet : le premier par ordre alphabétique (stable d'un appel à l'autre)
func (l ligneNavitia) trajet() string {
	noms := make([]string, len(l.Routes))
	for i, r := range l.Routes {
		noms[i] = r.Name
	}
	slices.Sort(noms)
	if len(noms) == 0 {
		return ""
	}
	return noms[0]
}
