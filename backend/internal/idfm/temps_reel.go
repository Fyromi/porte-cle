package idfm

import (
	"context"
	"net/url"
	"time"
)

// Passage : un train (ou bus, métro…) annoncé à un arrêt
type Passage struct {
	LigneRef       string    // STIF:Line::C01742:
	DestinationRef string    // terminus : STIF:StopArea:SP:43198: (un quai pour le métro)
	Destination    string    // nom du terminus, tel qu'annoncé
	Heure          time.Time // départ prévu (à défaut, arrivée prévue), exact
}

// Passages : prochains passages à l'arrêt arretRef (zone d'arrêt
// STIF:StopArea:SP:...:), toutes lignes confondues. La réponse contient aussi
// des trains déjà partis : c'est à l'appelant de trier (Filtrer).
func (c *Client) Passages(ctx context.Context, arretRef string) ([]Passage, error) {
	if _, ok := ArretNavitia(arretRef); !ok {
		return nil, ErreurRef(arretRef)
	}
	var rep reponseSIRI
	if err := c.get(ctx, "/stop-monitoring", url.Values{"MonitoringRef": {arretRef}}, &rep); err != nil {
		return nil, err
	}
	passages := []Passage{}
	for _, livraison := range rep.Siri.ServiceDelivery.StopMonitoringDelivery {
		for _, v := range livraison.MonitoredStopVisit {
			if p, ok := v.passage(); ok {
				passages = append(passages, p)
			}
		}
	}
	return passages, nil
}

// passage convertit une visite ; faux si elle n'a rien à afficher
func (v visite) passage() (Passage, bool) {
	vj := v.MonitoredVehicleJourney
	h := vj.MonitoredCall.heure()
	if !v.repart() || vj.MonitoredCall.supprime() || h.IsZero() {
		return Passage{}, false
	}
	p := Passage{LigneRef: vj.LineRef.Value, DestinationRef: vj.DestinationRef.Value, Heure: h}
	if len(vj.DestinationName) > 0 {
		p.Destination = vj.DestinationName[0].Value
	}
	return p, true
}

// repart : le train ne finit pas son trajet ici (sinon pas de terminus, ou
// le terminus est cet arrêt)
func (v visite) repart() bool {
	dest := v.MonitoredVehicleJourney.DestinationRef.Value
	return dest != "" && dest != v.MonitoringRef.Value
}

func (a appel) supprime() bool {
	return a.DepartureStatus == "cancelled" || a.ArrivalStatus == "cancelled"
}

// heure : départ prévu, à défaut arrivée prévue
func (a appel) heure() time.Time {
	if a.ExpectedDepartureTime.IsZero() {
		return a.ExpectedArrivalTime.Time
	}
	return a.ExpectedDepartureTime.Time
}
