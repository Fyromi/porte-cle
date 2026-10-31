// Backend du porte-clé horaires : interroge le temps réel IDFM, envoie au
// porte-clé (par le bark-server existant) les favoris qui ont du nouveau, et
// sert le frontend qui choisit ces favoris.
package main

import (
	"context"
	"log"
	"net/http"
	"os/signal"
	"path/filepath"
	"syscall"

	"porte-cle/backend/internal/api"
	"porte-cle/backend/internal/bark"
	"porte-cle/backend/internal/envoi"
	"porte-cle/backend/internal/favoris"
	"porte-cle/backend/internal/idfm"
	"porte-cle/frontend"
)

func main() {
	log.SetFlags(log.Ldate | log.Ltime)
	cfg, err := lireConfig()
	if err != nil {
		log.Fatal(err)
	}
	ctx, arreter := signal.NotifyContext(context.Background(), syscall.SIGINT, syscall.SIGTERM)
	defer arreter()

	if err := servir(ctx, cfg.adresse, assembler(ctx, cfg)); err != nil {
		log.Fatal(err)
	}
}

// assembler les paquets : la boucle d'envoi tourne en fond, l'API et le
// frontend répondent aux requêtes
func assembler(ctx context.Context, cfg config) http.Handler {
	prim := idfm.Nouveau(cfg.jetonIDFM)
	fichier := favoris.Fichier{Chemin: filepath.Join(cfg.dossier, "favoris.json")}
	service := envoi.Nouveau(envoi.Config{
		Source: prim, Envoyeur: envoyeur(cfg), Lecteur: fichier,
		QuotaJour: cfg.quotaIDFM, Simulation: cfg.simulation,
	})
	go service.Lancer(ctx)
	return api.Nouvelle(fichier, service, prim).Routes(frontend.Fichiers)
}

// envoyeur : bark-server, ou rien du tout en simulation
func envoyeur(cfg config) envoi.Envoyeur {
	if cfg.simulation {
		log.Print("SIMULATION : les messages sont affichés ici, rien n'est envoyé")
		return envoi.Journal{}
	}
	return bark.Nouveau(cfg.urlBark, cfg.cleBark)
}
