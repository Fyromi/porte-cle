package envoi

import (
	"context"
	"sync"
	"testing"
	"time"

	"porte-cle/backend/internal/favoris"
	"porte-cle/backend/internal/idfm"
)

// fausseSource : le temps réel, réglé par le test
type fausseSource struct {
	passages map[string][]idfm.Passage
	panne    error
	appels   int
}

func (f *fausseSource) Passages(_ context.Context, ref string) ([]idfm.Passage, error) {
	f.appels++
	return f.passages[ref], f.panne
}

// fauxBark : garde les notifications reçues ("horaires-1 PC3;...")
type fauxBark struct {
	recues []string
	panne  error
}

func (f *fauxBark) Envoyer(_ context.Context, corps, id string) error {
	if f.panne == nil {
		f.recues = append(f.recues, id+" "+corps)
	}
	return f.panne
}

func (f *fauxBark) Ping(context.Context) error { return f.panne }

// fauxFichier : favoris.json ; err simule un NAS injoignable
type fauxFichier struct {
	liste favoris.Liste
	err   error
}

func (f fauxFichier) Lire() (favoris.Liste, error) { return f.liste, f.err }

// favori de la ligne "A" à l'arrêt "VdE", vers dest
func favori(dest string) favoris.Favori {
	return favoris.Favori{Ligne: "RER A", Arret: "VdE", Direction: dest, Source: "idfm",
		ArretRef: "VdE", LigneRefs: []string{"A"}, DestinationRef: dest}
}

// banc : un service avec 2 favoris au même arrêt (SGL puis Cergy), une
// horloge réglée par le test, un faux temps réel et un faux bark-server
type banc struct {
	service *Service
	source  *fausseSource
	bark    *fauxBark

	mu         sync.Mutex // la boucle lit l'horloge en fond (boucle_test.go)
	maintenant time.Time
}

func (b *banc) heure() time.Time {
	b.mu.Lock()
	defer b.mu.Unlock()
	return b.maintenant
}

// regler l'horloge du service
func (b *banc) regler(t time.Time) {
	b.mu.Lock()
	b.maintenant = t
	b.mu.Unlock()
}

func nouveauBanc(debut time.Time) *banc {
	liste := favoris.Liste{Favoris: []favoris.Favori{favori("SGL"), favori("Cergy")}}
	return nouveauBancAvec(debut, fauxFichier{liste: liste})
}

// nouveauBancAvec : le banc, avec son propre favoris.json
func nouveauBancAvec(debut time.Time, fichier fauxFichier) *banc {
	b := &banc{source: &fausseSource{passages: map[string][]idfm.Passage{}}, bark: &fauxBark{}, maintenant: debut}
	b.service = Nouveau(Config{Source: b.source, Envoyeur: b.bark, Lecteur: fichier, QuotaJour: 1000000})
	b.service.horloge = b.heure
	return b
}

// trains : les prochains passages vers dest annoncés par le temps réel
func (b *banc) trains(dest string, hhmm ...int) {
	var garde []idfm.Passage
	for _, p := range b.source.passages["VdE"] {
		if p.DestinationRef != dest {
			garde = append(garde, p)
		}
	}
	for _, h := range heures(hhmm...) {
		garde = append(garde, idfm.Passage{LigneRef: "A", DestinationRef: dest, Heure: h})
	}
	b.source.passages["VdE"] = garde
}

// cycle à hh:mm ; renvoie les notifications parties pendant ce cycle
func (b *banc) cycle(hh, mm int) []string {
	return b.cycleLe(paris(hh, mm))
}

func (b *banc) cycleLe(t time.Time) []string {
	b.regler(t)
	avant := len(b.bark.recues)
	b.service.cycle(context.Background())
	return b.bark.recues[avant:]
}

// attendre : exactement n notifications, sinon le test échoue
func attendre(t *testing.T, quand string, recues []string, n int) {
	t.Helper()
	if len(recues) != n {
		t.Fatalf("%s : %d notifications au lieu de %d : %q", quand, len(recues), n, recues)
	}
}
