# PCB du porte-clé

Projet KiCad 10 : ouvrir `porte_cle.kicad_pro`.

ERC 0, DRC 0, parité schéma/PCB 0.

## Choix

- PCB 57 × 27 mm, **0,8 mm**, 2 couches. Écran collé sur la face avant (aucun composant
  dessus), tout le reste au dos.
- XIAO à droite, USB-C sur la tranche du bas, antenne en haut (zone sans cuivre).
  Encoche dans le PCB sous l'USB-C (pattes traversantes du blindage).
- Batterie Jauch LP402535JU+PCM+2 WIRES 50MM (37 × 25,5 × 4,5 mm, 380 mAh, Farnell 4551038) posée par-dessus le connecteur
  de la nappe, surélevée de 2,2 mm. Fils soudés sur J2 (pas de connecteur : trop haut).
- Boutons sur la tranche du haut : SW1 Suivant, SW2 Précédent (Panasonic EVQ-PUB02K).
- Pas de bouton reset : pour reflasher, ouvrir le dos et utiliser celui de la XIAO.
- Connecteur de nappe Hirose FH12-24S-0.5SH(55) (LCSC C202112).
  Les signaux de l'écran sortent par la gauche du connecteur (éventail + vias). Repliée, la broche
  1 de la nappe arrive sur la pastille 24 du connecteur (pastille k = broche 25-k).
- Convertisseur haute tension : schéma de référence de la fiche Good Display GDEY0213B74.

## Commande JLCPCB

- Fichiers : `fab/porte_cle_gerbers.zip`, `fab/porte_cle_bom.csv`, `fab/porte_cle_cpl.csv`.
- PCB : 2 couches, épaisseur **0,8 mm**, finition **ENIG** (pastilles plates : pas de
  0,5 mm et pastilles crénelées), couleur au choix.
- Assemblage (PCBA) : face **Bottom** uniquement. La XIAO est une pièce
  « étendue » : JLCPCB la fournit et la soude.
- Dans l'aperçu de placement de JLCPCB, vérifier l'orientation de : D1-D3 (barre
  de cathode), Q1 (broche 1), J1 (clapet vers le bord gauche vu de face, donc vers la
  nappe), U1 (USB-C dans l'encoche). Comparer avec `out/render_dos.png`.
- Le stock affiché par JLCPCB fait foi. Bobine de secours : SMNR3015-470MT.
