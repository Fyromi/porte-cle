package idfm

import (
	"context"
	"net/url"
)

// Arret : une zone d'arrêt desservie par une ligne
type Arret struct {
	Ville string
	Nom   string
	Ref   string // au format du temps réel : STIF:StopArea:SP:68266:
}

// zoneNavitia : une zone d'arrêt dans les réponses Navitia
type zoneNavitia struct {
	ID                    string `json:"id"`
	Name                  string `json:"name"`
	AdministrativeRegions []struct {
		Name  string `json:"name"`
		Level int    `json:"level"`
	} `json:"administrative_regions"`
}

// ArretsDeLigne : les zones d'arrêt de la ligne (format du temps réel)
func (c *Client) ArretsDeLigne(ctx context.Context, ligneRef string) ([]Arret, error) {
	id, ok := LigneNavitia(ligneRef)
	if !ok {
		return nil, ErreurRef(ligneRef)
	}
	var rep struct {
		StopAreas []zoneNavitia `json:"stop_areas"`
	}
	chemin := cheminNavitia + "/lines/" + url.PathEscape(id) + "/stop_areas"
	if err := c.get(ctx, chemin, url.Values{"count": {"500"}, "depth": {"1"}}, &rep); err != nil {
		return nil, err
	}
	var arrets []Arret
	for _, z := range rep.StopAreas {
		if ref, ok := ArretSIRI(z.ID); ok {
			arrets = append(arrets, Arret{Ville: z.commune(), Nom: z.Name, Ref: ref})
		}
	}
	return arrets, nil
}

// commune : la région administrative de niveau 8
func (z zoneNavitia) commune() string {
	for _, r := range z.AdministrativeRegions {
		if r.Level == 8 {
			return r.Name
		}
	}
	return ""
}
