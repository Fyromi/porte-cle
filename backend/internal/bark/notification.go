package bark

// notification : le JSON attendu par /push
type notification struct {
	DeviceKey string `json:"device_key"`
	Title     string `json:"title"`
	Body      string `json:"body"`
	Level     string `json:"level"`     // passive : Centre de notifications, sans bannière ni son
	ID        string `json:"id"`        // même id = remplace la notification précédente
	IsArchive string `json:"isArchive"` // "0" : pas d'historique dans l'app Bark
	Group     string `json:"group"`     // regroupe les horaires dans le Centre de notifications
}

// notification silencieuse : le porte-clé la lit, l'iPhone reste muet
func (c *Client) notification(corps, id string) notification {
	return notification{
		DeviceKey: c.cle,
		Title:     "Horaires",
		Body:      corps,
		Level:     "passive",
		ID:        id,
		IsArchive: "0",
		Group:     "horaires",
	}
}
