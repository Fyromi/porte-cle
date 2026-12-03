# PCB du porte-clé

Projet KiCad 10 : ouvrir `porte_cle.kicad_pro`.

ERC 0, DRC 0, parité schéma/PCB 0.

**La carte à commander est la variante `variante_dessus/`** : la même carte retournée en
miroir (assemblage JLCPCB Économique : une seule face, le dessus).

## Choix

- PCB 57 × 27 mm, **0,8 mm**, 2 couches. Écran collé sur la face avant (aucun composant
  dessus), tout le reste au dos.
- XIAO à droite, USB-C sur la tranche du bas, antenne en haut (zone sans cuivre).
  Encoche dans le PCB sous l'USB-C (pattes traversantes du blindage).
- Batterie Jauch LP402535JU+PCM+2 WIRES 50MM (37 × 25,5 × 4,5 mm, 380 mAh, Farnell 4551038) posée par-dessus le connecteur
  de la nappe, surélevée de 2,2 mm. Fils soudés sur J2 (pas de connecteur : trop haut).
- Boutons sur la tranche du haut : SW1 Suivant, SW2 Précédent (Panasonic EVQ-PUB02K).
- Pas de bouton reset : pour reflasher, ouvrir le dos et utiliser celui de la XIAO.
- Connecteur de nappe **Jushuo AFC24-S24FIA-00** (LCSC C262683) : contacts **des deux
  côtés**, insertion par l'avant, clapet à l'arrière, 2,0 mm de haut. Empreinte faite
  d'après la fiche Jushuo (`lib/porte_cle.pretty`). La nappe entre comme elle arrive
  (« FPC-A002 » à l'opposé du PCB) et touche les contacts du haut.
  Pastilles au même endroit que le FH12 : repliée, la broche 1 de la nappe arrive sur la
  pastille 24 (pastille k = broche 25-k), en haut (y = 107,55). Entrée de la nappe à
  x = 108,5, butée à 110,6 (la nappe repliée finit vers 110,8 : elle bombe à peine).
- Sérigraphie du dos : référence à côté de chaque composant,
  rôle des points de test (TP1 3V3, TP2 GND, TP3 VBAT, TP4 BUSY), des boutons, de J1 et
  J2, « haute tension écran », et « Belo » au milieu.
- Convertisseur haute tension : schéma de référence de la fiche Good Display GDEY0213B74.

## Commande JLCPCB

- Fichiers (variante) : `variante_dessus/fab/COMMANDE_porte_cle_DESSUS_gerbers.zip`,
  `..._bom.csv`, `..._cpl.csv`.
- Réglages : 5 PCB dont 2 assemblés (PCBA **Économique**, face **Top**), 0,8 mm, HASL sans
  plomb, trous d'outillage H1/H2.
- Dans l'aperçu de placement de JLCPCB, vérifier : J1 (**fente d'entrée de la nappe
  vers le bord de la carte côté écran replié, clapet noir vers la XIAO**), D1-D3 (barre
  de cathode), Q1 (broche 1), U1 (USB-C dans l'encoche). Comparer avec `out/render_dos.png`
  (vu du dos).
- Le stock affiché par JLCPCB fait foi. Bobine de secours : SMNR3015-470MT.
- J1, SW1 et SW2 sont à tourner de 180° dans l'aperçu (poussoirs vers le bord, clapet
  de J1 vers l'intérieur).
