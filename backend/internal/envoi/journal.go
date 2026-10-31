package envoi

import "context"

// Journal : l'envoyeur de la simulation (SIMULATION=1). Rien ne part ; la
// boucle affiche dans les journaux les messages qu'elle aurait envoyés.
type Journal struct{}

// Envoyer ne fait rien
func (Journal) Envoyer(context.Context, string, string) error { return nil }

// Ping : toujours joignable
func (Journal) Ping(context.Context) error { return nil }
