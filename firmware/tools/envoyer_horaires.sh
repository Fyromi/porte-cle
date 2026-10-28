#!/usr/bin/env bash
# Faux serveur : invente des horaires et les envoie par bark-server, une
# notification par favori (format PC3), avec les mêmes règles que le futur
# backend :
#
#   - toutes les 30 s, il regarde les horaires (ici inventés) ;
#   - il ne renvoie qu'un favori qui a du nouveau : un retard, ou plus que
#     2 passages (on renvoie alors les 6 suivants) ;
#   - au plus un envoi par minute et par favori ;
#   - si rien n'est parti depuis 5 min, message de contrôle : un favori,
#     chacun son tour (sans message pendant 7 min, le porte-clé affiche un
#     nuage barré) ;
#   - la nuit (00:00 → 05:58), rien ; reprise à 05:59 avec tous les favoris,
#     pour que le porte-clé ait des horaires frais à la fin de sa nuit (06:00).
#
# Une notification par favori : iOS coupe le texte d'une notification vers
# 256 caractères. Le porte-clé calcule lui-même "dans N min".
#
# Usage :
#   BARK_KEY=ta-cle ./tools/envoyer_horaires.sh            # un envoi de chaque favori
#   BARK_KEY=ta-cle ./tools/envoyer_horaires.sh --boucle   # serveur simulé
#   BARK_URL=http://autre:8090 BARK_KEY=... ./tools/envoyer_horaires.sh
#   NB_FAVORIS=4 BARK_KEY=... ./tools/envoyer_horaires.sh --boucle   # seulement les 4 premiers (1 à 25)
#
# BARK_KEY : la clé d'appareil affichée dans l'app Bark pour ton serveur.

set -euo pipefail

: "${BARK_KEY:?Définis BARK_KEY (la clé d'appareil affichée dans l'app Bark)}"
BARK_URL="${BARK_URL:-http://localhost:8090}"

VERIF="${VERIF:-30}" # secondes entre deux vérifications
CONTROLE=300         # message de contrôle si rien envoyé depuis (s)
ECART_MIN=60         # au plus un envoi par minute et par favori (s)
PASSAGES=6           # passages envoyés par favori (6 au plus pour le porte-clé)
RETARD_CHANCE=60     # 1 chance sur N, par vérification et par favori, d'un retard
REPRISE=559          # HHMM : fin de la nuit du serveur, 1 min avant celle du porte-clé

# ligne|arret|direction (vrai terminus), dans l'ordre d'affichage, avec les
# minutes entre deux trains de ce terminus. Un favori par terminus, comme sur
# les écrans en gare. Terminus plausibles, à remplacer par
# ceux que donnera Navitia.
TOUS_FAVORIS=(
	# Val d'Europe -> Panthéon-Assas (RER A, puis RER B à Châtelet)
	"RER A|Val d'Europe|St-Germain-en-Laye"          12
	"RER A|Val d'Europe|Cergy-le-Haut"               15
	"RER A|Val d'Europe|Poissy"                      20
	"RER B|Chatelet-Les Halles|Robinson"             10
	"RER B|Chatelet-Les Halles|St-Remy-les-Chevreuse" 10
	"RER B|Chatelet-Les Halles|Massy-Palaiseau"      15
	# Panthéon-Assas -> Val d'Europe
	"RER B|Luxembourg|Aeroport CDG 2"                10
	"RER B|Luxembourg|Mitry-Claye"                   10
	"RER A|Chatelet-Les Halles|Marne-la-Vallee Chessy" 10
	# Le Bourget -> Esbly / -> Val d'Europe (RER B vers Paris)
	"RER B|Le Bourget|Robinson"                      10
	"RER B|Le Bourget|St-Remy-les-Chevreuse"         10
	"RER B|Le Bourget|Massy-Palaiseau"               15
	"P|Gare de l'Est|Meaux"                          15
	# Esbly -> Le Bourget / Val d'Europe -> Le Bourget
	"P|Esbly|Paris Est"                              15
	"RER B|Gare du Nord|Aeroport CDG 2"              10
	"RER B|Gare du Nord|Mitry-Claye"                 10
	"RER B|Chatelet-Les Halles|Aeroport CDG 2"       10
	"RER B|Chatelet-Les Halles|Mitry-Claye"          10
	# Pour compléter jusqu'à 25 et voir tous les logos
	"M1|Nation|Chateau de Vincennes"                 3
	"M1|Nation|La Defense"                           3
	"M14|Bercy|Saint-Denis Pleyel"                   2
	"M14|Bercy|Aeroport d'Orly"                      2
	"T3a|Porte de Vincennes|Pont du Garigliano"      6
	"TER|Belfort|Mulhouse"                           30
	"TER|Belfort|Besancon"                           60
)
NB_FAVORIS="${NB_FAVORIS:-$(( ${#TOUS_FAVORIS[@]} / 2 ))}"

if (( NB_FAVORIS < 1 || NB_FAVORIS > ${#TOUS_FAVORIS[@]} / 2 )); then
	echo "NB_FAVORIS doit être entre 1 et $(( ${#TOUS_FAVORIS[@]} / 2 ))" >&2
	exit 1
fi

# Les NB_FAVORIS premiers : nom dans FAVORIS, fréquence dans FREQUENCE
FAVORIS=()
FREQUENCE=()
for (( k = 0; k < NB_FAVORIS; k++ )); do
	FAVORIS+=("${TOUS_FAVORIS[2 * k]}")
	FREQUENCE+=("${TOUS_FAVORIS[2 * k + 1]}")
done

departs=()           # par favori : heures de passage (secondes epoch) séparées par des espaces
attente=()           # par favori : raison d'un envoi à faire (vide : rien)
envoye_a=()          # par favori : heure (epoch) du dernier envoi réussi
dernier_envoi=0      # dernier envoi réussi, tous favoris confondus
tour_controle=0      # favori renvoyé par le prochain message de contrôle
en_nuit=0

# Complète la liste du favori $1 jusqu'à $PASSAGES passages
remplir() {
	local i=$1 t
	local liste=(${departs[i]:-})

	if (( ${#liste[@]} > 0 )); then
		t=${liste[-1]}
	else
		t=$(( $(date +%s) + RANDOM % (FREQUENCE[i] * 60) - FREQUENCE[i] * 60 ))
	fi
	while (( ${#liste[@]} < PASSAGES )); do
		t=$(( t + FREQUENCE[i] * 60 ))
		liste+=("$t")
	done
	departs[i]="${liste[*]}"
}

# Retire les trains partis. Réussit s'il faut renvoyer la liste.
purger() {
	local i=$1 maintenant=$2 t
	local garde=()

	for t in ${departs[i]:-}; do
		if (( t >= maintenant )); then garde+=("$t"); fi
	done
	departs[i]="${garde[*]}"
	(( ${#garde[@]} <= 2 ))
}

# Retarde tous les trains du favori $1 de 1 à 3 min
retarder() {
	local i=$1 decale=$(( (RANDOM % 3 + 1) * 60 )) t
	local liste=()

	for t in ${departs[i]:-}; do
		liste+=("$(( t + decale ))")
	done
	departs[i]="${liste[*]}"
	echo "$(date +%T) retard de $(( decale / 60 )) min : $(cut -d'|' -f1,2 <<< "${FAVORIS[i]}")"
}

# Message PC3 du favori $1 : "PC3;HH:MM:SS;i/n;ligne|arret|direction|HH:MM,..."
payload() {
	local i=$1 t
	local heures=()

	for t in ${departs[i]:-}; do
		heures+=("$(date -d "@$t" +%H:%M)")
	done
	echo "PC3;$(date +%T);$(( i + 1 ))/${#FAVORIS[@]};${FAVORIS[i]}|$(IFS=,; echo "${heures[*]:--}")"
}

# JSON de bark-server, un id par favori. PC3 ne contient ni " ni \.
json() {
	printf '{"device_key":"%s","title":"Horaires","body":"%s","level":"passive","id":"horaires-%d","isArchive":"0","group":"horaires"}' \
		"$BARK_KEY" "$1" "$2"
}

# Envoie le favori $1 (raison $2). Échoue sans noter l'envoi si bark-server
# refuse : la raison reste en attente et l'envoi est retenté au tour suivant.
envoyer() {
	local i=$1 msg
	msg="$(payload "$i")"
	# Sans LD_LIBRARY_PATH : dans un terminal configuré pour le SDK Nordic,
	# il pointe vers les bibliothèques de la toolchain et casse le curl du système.
	# --max-time : bark-server peut attendre Apple jusqu'à ~30 s avant de répondre 500
	if ! env -u LD_LIBRARY_PATH curl -fsS --max-time 45 -X POST -H 'Content-Type: application/json' \
		-d "$(json "$msg" $(( i + 1 )))" "$BARK_URL/push" > /dev/null; then
		echo "$(date +%T) échec de l'envoi ($2), nouvel essai au prochain tour" >&2
		return 1
	fi
	echo "$(date +%T) envoyé ($2) : $msg"
	envoye_a[i]=$(date +%s)
	dernier_envoi=${envoye_a[i]}
}

# Met tous les favoris en attente d'envoi (démarrage, reprise après la nuit)
tout_envoyer() {
	local i
	for i in "${!FAVORIS[@]}"; do attente[i]="$1"; done
}

# Met à jour les trains et met en attente les favoris qui ont changé
changements() {
	local maintenant=$1 i

	for i in "${!FAVORIS[@]}"; do
		if purger "$i" "$maintenant"; then
			attente[i]="liste presque vide"
		fi
		if (( RANDOM % RETARD_CHANCE == 0 )); then
			retarder "$i"
			attente[i]="retard"
		fi
	done
}

# Rien d'envoyé depuis CONTROLE : un favori, chacun son tour
controle() {
	local maintenant=$1

	if [[ -z "${attente[*]// /}" ]] && (( maintenant - dernier_envoi >= CONTROLE )); then
		attente[tour_controle]="contrôle"
		tour_controle=$(( (tour_controle + 1) % ${#FAVORIS[@]} ))
	fi
}

# Envoie les favoris en attente, au plus un envoi par minute et par favori
envoyer_attente() {
	local maintenant=$1 i

	for i in "${!FAVORIS[@]}"; do
		if [[ -z "${attente[i]:-}" ]] || (( maintenant - ${envoye_a[i]:-0} < ECART_MIN )); then
			continue
		fi
		remplir "$i"
		if envoyer "$i" "${attente[i]}"; then
			attente[i]=""
		fi
	done
}

# Avant 05:59 : le serveur ne fait rien
est_la_nuit() {
	(( 10#$(date +%H%M) < REPRISE ))
}

# Une vérification
verifier() {
	local maintenant

	if est_la_nuit; then
		en_nuit=1
		return
	fi
	if (( en_nuit )); then
		en_nuit=0
		tout_envoyer "reprise après la nuit"
	fi

	maintenant=$(date +%s)
	changements "$maintenant"
	controle "$maintenant"
	envoyer_attente "$maintenant"
}

for i in "${!FAVORIS[@]}"; do remplir "$i"; done
tout_envoyer "démarrage"
envoyer_attente "$(date +%s)"

if [[ "${1:-}" == "--boucle" ]]; then
	while true; do
		sleep "$VERIF"
		verifier
	done
fi
