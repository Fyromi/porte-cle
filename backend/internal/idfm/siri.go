package idfm

import "time"

// Réponse SIRI Lite de "Prochains passages – requête unitaire", réduite aux
// champs utiles.
type reponseSIRI struct {
	Siri struct {
		ServiceDelivery struct {
			StopMonitoringDelivery []struct {
				MonitoredStopVisit []visite
			}
		}
	}
}

// valeur : SIRI Lite met chaque texte dans {"value": "..."}
type valeur struct {
	Value string `json:"value"`
}

// visite : un train (bus, métro…) annoncé à l'arrêt
type visite struct {
	MonitoringRef           valeur
	MonitoredVehicleJourney struct {
		LineRef         valeur
		DestinationRef  valeur
		DestinationName []valeur
		MonitoredCall   appel
	}
}

// appel : le passage du train à cet arrêt
type appel struct {
	ExpectedDepartureTime time.Time
	ExpectedArrivalTime   time.Time
	DepartureStatus       string
	ArrivalStatus         string
}
