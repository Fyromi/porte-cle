package envoi

import (
	"context"
	"time"

	"porte-cle/backend/internal/favoris"
	"porte-cle/backend/internal/idfm"
	"porte-cle/backend/internal/pc3"
)

// Source : les prochains passages à un arrêt (idfm.Client)
type Source interface {
	Passages(ctx context.Context, arretRef string) ([]idfm.Passage, error)
}

// Envoyeur : bark-server, ou le Journal en simulation
type Envoyeur interface {
	Envoyer(ctx context.Context, corps, id string) error
	Ping(ctx context.Context) error
}

// Lecteur : favoris.json
type Lecteur interface {
	Lire() (favoris.Liste, error)
}

// Config du service
type Config struct {
	Source     Source
	Envoyeur   Envoyeur
	Lecteur    Lecteur
	QuotaJour  int  // quota quotidien de la requête unitaire PRIM
	Simulation bool // rien ne part : les messages sont seulement affichés
}

// Service : la boucle d'envoi. Une seule goroutine (Lancer) possède l'état
// des favoris ; l'API lui parle par des canaux (commandes.go) et lit une
// copie de l'état (etat.go).
type Service struct {
	Config
	horloge func() time.Time

	listes chan favoris.Liste // nouvelle liste enregistrée
	forcer chan struct{}      // envoi immédiat demandé

	// Propre à la boucle
	suivis           []*suivi
	listeLue         bool                        // favoris.json lu au moins une fois
	aReprendre       string                      // tout renvoyer au prochain cycle de jour : pourquoi
	dernierEnvoi     time.Time                   // dernier envoi réussi, tous favoris confondus
	envoiPlace       [pc3.MaxTotal + 1]time.Time // dernier envoi réussi par place : id Bark horaires-<place>
	videEnAttente    string                      // raison d'un envoi 0/0 à faire (liste vide, vide.go)
	prochainControle int                         // favori du prochain message de contrôle
	pannes           pannes

	etat instantane // copie publiée pour l'API
}

// Nouveau service
func Nouveau(cfg Config) *Service {
	return &Service{
		Config:  cfg,
		horloge: time.Now,
		listes:  make(chan favoris.Liste, 1),
		forcer:  make(chan struct{}, 1),
	}
}
