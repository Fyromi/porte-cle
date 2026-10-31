package bark

import (
	"context"
	"encoding/json"
	"net/http"
	"net/http/httptest"
	"testing"
)

// fauxBark : répond code à /push et garde la dernière notification reçue
func fauxBark(t *testing.T, code int, recue *notification) *Client {
	t.Helper()
	srv := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		json.NewDecoder(r.Body).Decode(recue)
		w.WriteHeader(code)
		json.NewEncoder(w).Encode(map[string]any{"code": code, "message": "test"})
	}))
	t.Cleanup(srv.Close)
	return Nouveau(srv.URL, "cle-test")
}

func TestEnvoyer(t *testing.T) {
	var recue notification
	c := fauxBark(t, http.StatusOK, &recue)
	if err := c.Envoyer(context.Background(), "PC3;...", "horaires-2"); err != nil {
		t.Fatal(err)
	}
	attendue := notification{DeviceKey: "cle-test", Title: "Horaires", Body: "PC3;...",
		Level: "passive", ID: "horaires-2", IsArchive: "0", Group: "horaires"}
	if recue != attendue {
		t.Errorf("reçue %+v", recue)
	}
}

func TestEnvoyerErreur(t *testing.T) {
	c := fauxBark(t, http.StatusInternalServerError, &notification{})
	if err := c.Envoyer(context.Background(), "PC3;...", "horaires-1"); err == nil {
		t.Error("500 : pas d'erreur")
	}
}
