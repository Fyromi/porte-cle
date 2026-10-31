// Package idfm interroge les API PRIM d'Île-de-France Mobilités : prochains
// passages (temps réel, SIRI Lite) et Calculateur (Navitia, pour choisir
// lignes et arrêts).
package idfm

import (
	"context"
	"encoding/json"
	"fmt"
	"net/http"
	"net/url"
	"time"
)

const urlPRIM = "https://prim.iledefrance-mobilites.fr/marketplace"

// Client PRIM. Le jeton part dans l'en-tête "apikey", jamais dans l'URL :
// il n'apparaît donc ni dans les erreurs ni dans les journaux.
type Client struct {
	jeton string
	base  string
	http  *http.Client
}

// Nouveau client avec le jeton PRIM (IDFM_API_KEY)
func Nouveau(jeton string) *Client {
	return &Client{
		jeton: jeton,
		base:  urlPRIM,
		http:  &http.Client{Timeout: 20 * time.Second},
	}
}

// get appelle chemin?params et décode la réponse JSON dans dest
func (c *Client) get(ctx context.Context, chemin string, params url.Values, dest any) error {
	req, err := c.requete(ctx, chemin, params)
	if err != nil {
		return err
	}
	rep, err := c.http.Do(req)
	if err != nil {
		return fmt.Errorf("PRIM injoignable : %w", err)
	}
	defer rep.Body.Close()
	if rep.StatusCode != http.StatusOK {
		return ErreurHTTP{Code: rep.StatusCode}
	}
	if err := json.NewDecoder(rep.Body).Decode(dest); err != nil {
		return fmt.Errorf("réponse PRIM illisible : %w", err)
	}
	return nil
}

// requete GET authentifiée par le jeton
func (c *Client) requete(ctx context.Context, chemin string, params url.Values) (*http.Request, error) {
	u := c.base + chemin
	if len(params) > 0 {
		u += "?" + params.Encode()
	}
	req, err := http.NewRequestWithContext(ctx, http.MethodGet, u, nil)
	if err != nil {
		return nil, err
	}
	req.Header.Set("apikey", c.jeton)
	req.Header.Set("Accept", "application/json")
	return req, nil
}
