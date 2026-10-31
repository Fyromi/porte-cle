package main

import (
	"errors"
	"fmt"
	"os"
	"strconv"
)

// config : tout vient de l'environnement (docker-compose.yml et .env)
type config struct {
	jetonIDFM  string // IDFM_API_KEY (secret)
	quotaIDFM  int    // IDFM_QUOTA_JOUR
	cleBark    string // BARK_DEVICE_KEY (secret)
	urlBark    string // BARK_URL
	dossier    string // DATA_DIR : dossier de favoris.json
	adresse    string // ADRESSE : écoute HTTP
	simulation bool   // SIMULATION=1 : afficher les messages au lieu de les envoyer
}

func lireConfig() (config, error) {
	quota, err := strconv.Atoi(valeur("IDFM_QUOTA_JOUR", "1000"))
	if err != nil || quota <= 0 {
		return config{}, fmt.Errorf("IDFM_QUOTA_JOUR invalide : %q", os.Getenv("IDFM_QUOTA_JOUR"))
	}
	c := config{
		jetonIDFM:  os.Getenv("IDFM_API_KEY"),
		quotaIDFM:  quota,
		cleBark:    os.Getenv("BARK_DEVICE_KEY"),
		urlBark:    valeur("BARK_URL", "http://bark:8080"),
		dossier:    valeur("DATA_DIR", "/data"),
		adresse:    valeur("ADRESSE", ":3000"),
		simulation: os.Getenv("SIMULATION") == "1",
	}
	return c, c.verifier()
}

// verifier : les secrets sont dans .env
func (c config) verifier() error {
	if c.jetonIDFM == "" {
		return errors.New("IDFM_API_KEY manquant (fichier .env)")
	}
	if c.cleBark == "" && !c.simulation {
		return errors.New("BARK_DEVICE_KEY manquant (fichier .env)")
	}
	return nil
}

// valeur d'une variable d'environnement, ou la valeur par défaut
func valeur(nom, defaut string) string {
	if v := os.Getenv(nom); v != "" {
		return v
	}
	return defaut
}
