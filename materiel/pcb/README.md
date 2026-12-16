# PCB du porte-clé

Projet KiCad 10 : ouvrir `porte_cle.kicad_pro`. Version actuelle : **v0.2**.

![Côté composants](out/render_composants.png)

## Les deux faces

- **Côté composants** : la XIAO, les boutons, le connecteur de la nappe et le
  circuit haute tension de l'écran. Dans KiCad, c'est la face **dessus**
  (assemblage JLCPCB Économique : une seule face, le dessus).
- **Côté écran** : l'écran y est collé, sans aucun composant. Dans KiCad, c'est
  la face **dessous**.

## Caractéristiques

- PCB 57 × 27 mm, **0,8 mm**, 2 couches.
- Seeed XIAO nRF52840 soudée à plat, USB-C sur la tranche du bas (encoche dans
  le PCB pour les pattes du blindage), antenne au bord, sans cuivre dessous.
- Écran e-paper 2,13" Good Display GDEY0213B74 (SSD1680), avec le circuit haute
  tension de référence de sa fiche (L1, Q1, D1-D3, R1, R2, C1-C10).
- Connecteur de nappe Jushuo AFC24-S24FIA-00 (LCSC C262683), à contacts des deux
  côtés : la nappe entre inscription « FPC-A002 » vers le haut.
- Boutons sur la tranche du haut : SW1 suivant, SW2 précédent (Panasonic EVQ-PUB02K).
  Pas de bouton reset : celui de la XIAO, sous le capot.
- Batterie Jauch LP402535JU (37 × 25,5 × 4,5 mm, 380 mAh), posée par-dessus le
  connecteur de la nappe, fils soudés sur J2.

| Point de test | Signal |
|---|---|
| TP1 | 3V3 |
| TP2 | GND |
| TP3 | VBAT |
| TP4 | BUSY de l'écran |

Contrôles : ERC 0, DRC 0, parité schéma/PCB 0 (`out/erc.rpt`, `out/drc.rpt`).

## Dossiers

```
porte_cle.kicad_*   projet, schéma, PCB
lib/                symboles, empreintes et modèle 3D de la XIAO
fabrication/        fichiers de commande JLCPCB (Gerbers, BOM, placement)
out/                schéma en PDF, rendus, rapports ERC et DRC
```

## Commande JLCPCB

- Fichiers : `fabrication/porte_cle_gerbers.zip`, `..._bom.csv`, `..._cpl.csv`.
- Réglages : 5 PCB dont 2 assemblés (PCBA **Économique**, face **Top**), 0,8 mm, HASL
  sans plomb, trous d'outillage H1/H2.
- Dans l'aperçu de placement, vérifier : D1-D3 (barre de cathode), Q1 (broche 1),
  U1 (USB-C dans l'encoche). Comparer avec `out/render_composants.png`.
- **J1, SW1 et SW2 sont à tourner de 180°** dans l'aperçu : poussoirs vers le bord,
  clapet de J1 vers l'intérieur.
- Bobine de secours si L1 manque : SMNR3015-470MT (C135243).
