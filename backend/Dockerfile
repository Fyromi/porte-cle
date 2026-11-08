# Image du porte-clé : un seul binaire Go, le backend, qui sert aussi le
# frontend. Construite depuis la racine du dépôt (go.mod, backend/, frontend/).

# Compilation : les tests passent avant le binaire, sinon pas d'image. Le
# cache de Go est gardé d'une construction à l'autre (--mount=type=cache) :
# seul ce qui a changé est recompilé et retesté.
FROM docker.io/library/golang:1.25-alpine AS compilation
WORKDIR /src
COPY go.mod ./
COPY backend ./backend
COPY frontend ./frontend
RUN --mount=type=cache,target=/root/.cache/go-build \
    CGO_ENABLED=0 go vet ./... \
 && CGO_ENABLED=0 go test ./... \
 && CGO_ENABLED=0 go build -trimpath -ldflags="-s -w" -o /porte-cle ./backend

# Exécution : distroless static (ni shell ni paquets ; certificats HTTPS
# compris). Les fuseaux horaires sont dans le binaire (time/tzdata).
FROM gcr.io/distroless/static-debian12:nonroot
COPY --from=compilation /porte-cle /porte-cle
EXPOSE 3000
ENTRYPOINT ["/porte-cle"]
