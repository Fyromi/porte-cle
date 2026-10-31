// Package bark est le client du bark-server existant (même compose :
// http://bark:8080).
package bark

import (
	"bytes"
	"context"
	"encoding/json"
	"fmt"
	"io"
	"net/http"
	"time"
)

// délai maximal d'une requête à bark-server
const delaiMax = 45 * time.Second

// Client bark-server. La clé d'appareil (BARK_DEVICE_KEY) ne part que dans le
// corps de la requête : elle n'apparaît ni dans les erreurs ni dans les journaux.
type Client struct {
	url  string
	cle  string
	http *http.Client
}

// Nouveau client : url de bark-server, clé d'appareil de l'iPhone
func Nouveau(url, cle string) *Client {
	return &Client{url: url, cle: cle, http: &http.Client{Timeout: delaiMax}}
}

// Envoyer une notification silencieuse (notification.go). id : un par
// favori, pour que chacun remplace sa propre notification.
func (c *Client) Envoyer(ctx context.Context, corps, id string) error {
	data, err := json.Marshal(c.notification(corps, id))
	if err != nil {
		return err
	}
	req, err := http.NewRequestWithContext(ctx, http.MethodPost, c.url+"/push", bytes.NewReader(data))
	if err != nil {
		return err
	}
	req.Header.Set("Content-Type", "application/json")
	return c.faire(req)
}

// Ping : bark-server répond-il ?
func (c *Client) Ping(ctx context.Context) error {
	req, err := http.NewRequestWithContext(ctx, http.MethodGet, c.url+"/ping", nil)
	if err != nil {
		return err
	}
	return c.faire(req)
}

// faire : la requête doit répondre 200 avec {"code":200,...}
func (c *Client) faire(req *http.Request) error {
	rep, err := c.http.Do(req)
	if err != nil {
		return fmt.Errorf("bark-server injoignable : %w", err)
	}
	defer rep.Body.Close()
	var corps struct {
		Code    int    `json:"code"`
		Message string `json:"message"`
	}
	data, _ := io.ReadAll(io.LimitReader(rep.Body, 4096))
	_ = json.Unmarshal(data, &corps) // corps illisible : Code reste à 0, donc erreur
	if rep.StatusCode != http.StatusOK || corps.Code != http.StatusOK {
		return fmt.Errorf("bark-server %d : %s", rep.StatusCode, corps.Message)
	}
	return nil
}
