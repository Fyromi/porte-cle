// Package frontend : les pages web (HTML, CSS, JavaScript sans framework).
// Ce fichier ne sert qu'à les inclure dans le binaire du backend, qui les
// sert sur "/" : un seul programme, une seule image Docker.
package frontend

import "embed"

// Fichiers servis sur "/"
//
//go:embed index.html css js lib
var Fichiers embed.FS
