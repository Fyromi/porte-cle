package favoris

import (
	"encoding/json"
	"errors"
	"fmt"
	"io/fs"
	"os"
	"path/filepath"
)

// Fichier : favoris.json, sur le NAS (monté dans le conteneur)
type Fichier struct {
	Chemin string
}

// Lire charge et valide la liste. Un fichier absent donne une liste vide
// (premier démarrage) ; un dossier injoignable (NAS) est une erreur.
func (f Fichier) Lire() (Liste, error) {
	data, err := os.ReadFile(f.Chemin)
	if errors.Is(err, fs.ErrNotExist) {
		_, errDossier := os.Stat(filepath.Dir(f.Chemin))
		return Liste{Favoris: []Favori{}}, errDossier
	}
	if err != nil {
		return Liste{}, err
	}
	return decoder(data)
}

// decoder le contenu de favoris.json, validé comme une liste reçue du frontend
func decoder(data []byte) (Liste, error) {
	var l Liste
	if err := json.Unmarshal(data, &l); err != nil {
		return Liste{}, fmt.Errorf("favoris.json illisible : %w", err)
	}
	l.Normaliser()
	if err := l.Valider(); err != nil {
		return Liste{}, fmt.Errorf("favoris.json invalide : %w", err)
	}
	if l.Favoris == nil {
		l.Favoris = []Favori{} // [] plutôt que null en JSON
	}
	return l, nil
}

// Ecrire enregistre la liste de façon atomique : fichier temporaire dans le
// même dossier puis renommage. Une coupure du NAS (montage NFS "soft") ne
// laisse jamais un favoris.json à moitié écrit.
func (f Fichier) Ecrire(l Liste) error {
	data, err := json.MarshalIndent(l, "", "  ")
	if err != nil {
		return err
	}
	tmp, err := os.CreateTemp(filepath.Dir(f.Chemin), ".favoris-*.json")
	if err != nil {
		return err
	}
	defer os.Remove(tmp.Name()) // sans effet une fois renommé
	if err := remplir(tmp, data); err != nil {
		return err
	}
	return os.Rename(tmp.Name(), f.Chemin)
}

// remplir le fichier temporaire, jusque sur le disque, puis le fermer
func remplir(tmp *os.File, data []byte) error {
	_, err := tmp.Write(append(data, '\n'))
	if err == nil {
		err = tmp.Sync()
	}
	if errFermer := tmp.Close(); err == nil {
		err = errFermer
	}
	if err == nil {
		err = os.Chmod(tmp.Name(), 0o644)
	}
	return err
}
