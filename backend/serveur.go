package main

import (
	"context"
	"errors"
	"log"
	"net/http"
	"time"
)

// servir les routes sur adresse jusqu'à l'arrêt du programme (ctx)
func servir(ctx context.Context, adresse string, routes http.Handler) error {
	serveur := &http.Server{
		Addr:              adresse,
		Handler:           routes,
		ReadHeaderTimeout: 10 * time.Second,
	}
	go func() {
		<-ctx.Done()
		fin, annuler := context.WithTimeout(context.Background(), 5*time.Second)
		defer annuler()
		serveur.Shutdown(fin)
	}()
	log.Printf("à l'écoute sur %s", adresse)
	if err := serveur.ListenAndServe(); !errors.Is(err, http.ErrServerClosed) {
		return err
	}
	return nil
}
