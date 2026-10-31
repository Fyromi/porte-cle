package favoris

import (
	"os"
	"path/filepath"
	"testing"
)

func TestFichierAbsent(t *testing.T) {
	f := Fichier{Chemin: filepath.Join(t.TempDir(), "favoris.json")}
	if l, err := f.Lire(); err != nil || len(l.Favoris) != 0 {
		t.Errorf("premier démarrage : %v, %v", l, err)
	}
	nas := Fichier{Chemin: filepath.Join(t.TempDir(), "nas-absent", "favoris.json")}
	if _, err := nas.Lire(); err == nil {
		t.Error("NAS injoignable : pas d'erreur")
	}
}

func TestFichierEcrireLire(t *testing.T) {
	dossier := t.TempDir()
	f := Fichier{Chemin: filepath.Join(dossier, "favoris.json")}
	ecrite := Liste{Favoris: []Favori{favoriValide()}}
	if err := f.Ecrire(ecrite); err != nil {
		t.Fatal(err)
	}
	lue, err := f.Lire()
	if err != nil || len(lue.Favoris) != 1 || lue.Favoris[0] != ecrite.Favoris[0] {
		t.Fatalf("relue : %v, %v", lue, err)
	}
	if restes, _ := filepath.Glob(filepath.Join(dossier, ".favoris-*")); len(restes) != 0 {
		t.Errorf("fichiers temporaires restés : %v", restes)
	}
}

func TestFichierInvalide(t *testing.T) {
	f := Fichier{Chemin: filepath.Join(t.TempDir(), "favoris.json")}
	os.WriteFile(f.Chemin, []byte(`{"favoris":[{"ligne":"x"}]}`), 0o644)
	if _, err := f.Lire(); err == nil {
		t.Error("fichier invalide accepté")
	}
}
