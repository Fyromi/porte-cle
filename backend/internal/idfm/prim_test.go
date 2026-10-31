package idfm

import (
	"net/http"
	"net/http/httptest"
	"os"
	"testing"
)

// clientTest : un Client branché sur un faux PRIM, qui répond le contenu de
// reponses[chemin] si le jeton est le bon, 404 sinon
func clientTest(t *testing.T, reponses map[string]string) *Client {
	t.Helper()
	srv := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		corps, ok := reponses[r.URL.Path]
		switch {
		case r.Header.Get("apikey") != "jeton-test":
			w.WriteHeader(http.StatusUnauthorized)
		case !ok:
			w.WriteHeader(http.StatusNotFound)
		default:
			w.Write([]byte(corps))
		}
	}))
	t.Cleanup(srv.Close)
	c := Nouveau("jeton-test")
	c.base = srv.URL
	return c
}

// fichierTest : le contenu d'un fichier de testdata/
func fichierTest(t *testing.T, nom string) string {
	t.Helper()
	data, err := os.ReadFile("testdata/" + nom)
	if err != nil {
		t.Fatal(err)
	}
	return string(data)
}
