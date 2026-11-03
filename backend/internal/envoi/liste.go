package envoi

import (
	"log"

	"porte-cle/backend/internal/favoris"
)

// lireListe : favoris.json, au démarrage puis à chaque cycle tant que le NAS
// ne répond pas (le service démarre quand même, avec une liste vide)
func (s *Service) lireListe() {
	l, err := s.Lecteur.Lire()
	if err != nil {
		s.pannes.nas.noter(s.horloge(), err)
		log.Printf("favoris.json : %v", err)
		return
	}
	s.pannes.nas.effacer()
	s.changerListe(l, "démarrage")
}

// changerListe remplace la liste en gardant l'état des favoris conservés
// (réordonnés ou non) ; tous partent : leurs places i/n ont pu changer.
func (s *Service) changerListe(l favoris.Liste, pourquoi string) {
	anciens := map[string]*suivi{}
	for _, sv := range s.suivis {
		anciens[identite(sv.favori)] = sv
	}
	s.suivis = make([]*suivi, len(l.Favoris))
	for i, f := range l.Favoris {
		sv, ok := anciens[identite(f)]
		if !ok {
			sv = &suivi{}
		}
		sv.favori = f
		s.suivis[i] = sv
	}
	s.listeLue = true
	s.prochainControle = 0
	s.toutRenvoyer(pourquoi, true)
	log.Printf("liste : %d favoris (%s)", len(l.Favoris), pourquoi)
}

// toutRenvoyer met tous les favoris en attente d'envoi ; liste vide : le
// message 0/0 (vide.go)
func (s *Service) toutRenvoyer(pourquoi string, immediat bool) {
	s.videEnAttente = ""
	if len(s.suivis) == 0 {
		s.videEnAttente = pourquoi
	}
	for _, sv := range s.suivis {
		sv.attente = pourquoi
		sv.immediat = immediat
	}
}

// arrets distincts à interroger (deux favoris au même arrêt partagent la
// même réponse temps réel)
func (s *Service) arrets() []string {
	vus := map[string]bool{}
	var arrets []string
	for _, sv := range s.suivis {
		if ref := sv.favori.ArretRef; !vus[ref] {
			vus[ref] = true
			arrets = append(arrets, ref)
		}
	}
	return arrets
}
