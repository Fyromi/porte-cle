package idfm

import "strings"

// Navitia et le temps réel n'écrivent pas les identifiants pareil, mais le
// code numérique est commun.
//
//	arrêt : stop_area:IDFM:68266  <->  STIF:StopArea:SP:68266:
//	ligne : line:IDFM:C01742      <->  STIF:Line::C01742:

const (
	prefixeArretNavitia = "stop_area:IDFM:"
	prefixeArretSIRI    = "STIF:StopArea:SP:"
	prefixeLigneNavitia = "line:IDFM:"
	prefixeLigneSIRI    = "STIF:Line::"
)

// ArretSIRI : identifiant Navitia d'un arrêt → identifiant du temps réel
func ArretSIRI(navitia string) (string, bool) {
	return convertir(navitia, prefixeArretNavitia, "", prefixeArretSIRI, ":")
}

// ArretNavitia : identifiant temps réel d'un arrêt → identifiant Navitia
func ArretNavitia(siri string) (string, bool) {
	return convertir(siri, prefixeArretSIRI, ":", prefixeArretNavitia, "")
}

// LigneSIRI : identifiant Navitia d'une ligne → identifiant du temps réel
func LigneSIRI(navitia string) (string, bool) {
	return convertir(navitia, prefixeLigneNavitia, "", prefixeLigneSIRI, ":")
}

// LigneNavitia : identifiant temps réel d'une ligne → identifiant Navitia
func LigneNavitia(siri string) (string, bool) {
	return convertir(siri, prefixeLigneSIRI, ":", prefixeLigneNavitia, "")
}

func convertir(id, avant, apres, nouvelAvant, nouvelApres string) (string, bool) {
	code, ok := strings.CutPrefix(id, avant)
	if !ok {
		return "", false
	}
	code, ok = strings.CutSuffix(code, apres)
	if !ok || code == "" || strings.Contains(code, ":") {
		return "", false
	}
	return nouvelAvant + code + nouvelApres, true
}
