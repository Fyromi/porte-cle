package idfm

import (
	"context"
	"testing"
)

const lignesMetro = `{"lines":[{"id":"line:IDFM:C01371","code":"1","name":"1","color":"FFBE00",
 "text_color":"000000","commercial_mode":{"id":"commercial_mode:Metro"},
 "routes":[{"name":"Nation - La Défense"},{"name":"La Défense - Nation"}]}]}`

const rechercheBus = `{"pt_objects":[
 {"name":"RATP Bus 21","line":{"id":"line:IDFM:C01073","code":"21","name":"21","commercial_mode":{"id":"commercial_mode:Bus"}}},
 {"name":"Tram T2","line":{"id":"line:IDFM:C01390","code":"T2","commercial_mode":{"id":"commercial_mode:Tramway"}}}]}`

const arretsRERA = `{"stop_areas":[{"id":"stop_area:IDFM:68266","name":"Val d'Europe",
 "administrative_regions":[{"name":"Île-de-France","level":4},{"name":"Serris","level":8}]}]}`

func TestLignesDuMode(t *testing.T) {
	c := clientTest(t, map[string]string{"/v2/navitia/commercial_modes/commercial_mode:Metro/lines": lignesMetro})
	lignes, err := c.LignesDuMode(context.Background(), "Metro")
	if err != nil || len(lignes) != 1 || lignes[0].Ref != "STIF:Line::C01371:" || lignes[0].Mode != "Metro" ||
		lignes[0].Trajet != "La Défense - Nation" {
		t.Errorf("%+v, %v", lignes, err)
	}
}

func TestChercherLignes(t *testing.T) {
	c := clientTest(t, map[string]string{"/v2/navitia/pt_objects": rechercheBus})
	lignes, err := c.ChercherLignes(context.Background(), "Bus", "2")
	if err != nil || len(lignes) != 1 || lignes[0].Nom != "21" {
		t.Errorf("seul le bus attendu : %+v, %v", lignes, err)
	}
}

func TestArretsDeLigne(t *testing.T) {
	c := clientTest(t, map[string]string{"/v2/navitia/lines/line:IDFM:C01742/stop_areas": arretsRERA})
	arrets, err := c.ArretsDeLigne(context.Background(), "STIF:Line::C01742:")
	if err != nil || len(arrets) != 1 || arrets[0] != (Arret{Ville: "Serris", Nom: "Val d'Europe", Ref: valDEurope}) {
		t.Errorf("%+v, %v", arrets, err)
	}
}
