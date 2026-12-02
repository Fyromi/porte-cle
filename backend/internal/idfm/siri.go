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
	ExpectedDepartureTime instant
	ExpectedArrivalTime   instant
	DepartureStatus       string
	ArrivalStatus         string
}

// instant : une heure SIRI. Une heure vide ("") est une heure inconnue, pas
// une réponse illisible ; les autres trains de la réponse restent valables.
type instant struct {
	time.Time
}

func (i *instant) UnmarshalJSON(b []byte) error {
	if string(b) == `""` {
		return nil
	}
	return i.Time.UnmarshalJSON(b)
}
