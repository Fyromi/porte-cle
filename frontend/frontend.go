// Package frontend : les pages web (HTML, CSS, JavaScript sans framework).
// Ce fichier ne sert qu'à les inclure dans le binaire du backend, qui les
// sert sur "/" : un seul programme, une seule image Docker.
package frontend

import "embed"

// Fichiers servis sur "/"
//
//go:embed index.html manifest.json css js lib icones
var Fichiers embed.FS
