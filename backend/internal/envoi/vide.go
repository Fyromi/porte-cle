package envoi

import (
	"context"
	"time"

	"porte-cle/backend/internal/pc3"
)

// La liste vide : un seul message, "PC3;HH:MM:SS;0/0", sur
// l'id Bark "horaires-0". Le porte-clé efface alors tous ses favoris et
// affiche « Aucun panneau a afficher » au lieu de garder les anciens. Il part
// comme « tous les favoris » (démarrage, liste vidée, reprise de 05:59,
// synchronisation : toutRenvoyer), et en contrôle toutes les 5 min tant que la
// liste reste vide.

// placeVide : la place (id Bark horaires-0) du message de liste vide
const placeVide = 0

// controlerVide : liste vide et rien envoyé depuis 5 min → 0/0.
// Seulement si favoris.json a été lu : un NAS injoignable au démarrage ne
// doit pas vider le porte-clé.
func (s *Service) controlerVide(maintenant time.Time) {
	if s.listeLue && s.videEnAttente == "" && maintenant.Sub(s.dernierEnvoi) >= delaiControle {
		s.videEnAttente = "contrôle"
	}
}

// envoyerVide : le message 0/0, s'il est attendu et que sa place est libre
func (s *Service) envoyerVide(ctx context.Context, cycle time.Time) {
	if s.videEnAttente == "" || !s.placeLibre(placeVide, cycle) {
		return
	}
	if s.pousser(ctx, cycle, placeVide, pc3.TexteVide(s.horloge()), s.videEnAttente) {
		s.videEnAttente = ""
	}
}
