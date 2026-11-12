# Diagnostic du porte-clé

Petit firmware qui vérifie que rien n'est cramé ni mal branché. Il ne touche
pas à l'appairage Bluetooth : après, il suffit de reflasher le vrai firmware.

## Lancer

```bash
cd firmware
west build -p -b xiao_ble -d build_diag tools/diag
```

Double appui sur reset → copier `build_diag/diag/zephyr/zephyr.uf2` sur le
disque USB. Ouvrir le terminal série tout de suite : les tests commencent
8 s après le démarrage. Bouton Suivant à la fin : relance (la carte redémarre).

Retour au vrai firmware : recopier `build/porte_cle/zephyr/zephyr.uf2`.

## Déroulé (~1 min)

| Test | Comment | Tu dois... |
|---|---|---|
| Écran : fil BUSY | BUSY bas au repos malgré le pull-up interne | — |
| Écran : fils SPI | commande « veille profonde » → BUSY passe haut | — |
| Écran : fil RST | reset matériel → l'écran sort de veille | — |
| Écran : refresh complet | tout noir, durée mesurée sur BUSY | regarder : **tout** noir, bande du haut comprise ? |
| (blanc) | tout blanc | regarder : la bande a-t-elle disparu ? |
| Écran : refresh partiel | cadre sur les 4 bords, ~650 ms | noter les bords visibles |
| Boutons | 20 s | appuyer sur Suivant puis Précédent |
| Alimentation 3,3 V | tension de la puce (ADC) | — |
| Batterie | pont diviseur de la XIAO | — |
| Chargeur | sortie CHG cohérente avec l'USB et la tension | — |
| Puce (température) | une puce chaude trahit un court-circuit | — |
| Flash externe | identifiant de la puce (85 60 15) | — |
| Radio Bluetooth | appareils entendus en 5 s | avoir son iPhone à côté |

Chaque test écrit `[ OK ]` ou `[ECHEC]` avec le détail, puis
`Resultat : x/y OK`. Le bilan s'affiche aussi sur l'écran.

## Différences avec le vrai firmware

- L'écran est démarré à la main (`zephyr,deferred-init`) : on teste ses fils
  avant.
- Hauteur déclarée 128 au lieu de 122 : le diagnostic écrit aussi les
  rangées en bordure que le vrai firmware n'écrit jamais (le driver ne sait
  écrire que par paquets de 8 rangées : 120 sur 122).
