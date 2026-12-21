# Firmware

Application Zephyr (nRF Connect SDK v3.4.3) pour la Seeed XIAO nRF52840.

## En bref

- Le porte-clé s'annonce en Bluetooth sous le nom **PorteCle**. Une fois
  appairé, il lit les notifications de l'iPhone (ANCS), garde celles du
  serveur (`PC3;...`, une par panneau) et les efface.
- Il lit l'heure de l'iPhone à chaque connexion et calcule lui-même les
  minutes restantes, chaque minute.
- L'écran n'est rafraîchi que si son contenu change : en partiel, et en
  complet toutes les 15 mises à jour.
- **Boutons** : panneau suivant / précédent. Les deux tenus 3 s puis
  relâchés : redémarrage. Tenus 10 s : oubli de l'iPhone.
- **Pages** : horaires, « En attente des horaires... », « Aucun panneau a
  afficher », « En charge », « Bonne nuit » (00:00 à 06:00), « Appairage en
  cours ».
- **Batterie** : mesurée au démarrage, à 06:00, à 15:00 et en fin de charge ;
  affichée par la jauge (trait entre les deux passages) et publiée en
  Bluetooth (widget Batteries de l'iPhone).

## Arborescence

```
firmware/
├── CMakeLists.txt            fichiers à compiler
├── Kconfig                   options de l'application (CONFIG_APP_*)
├── prj.conf                  briques Zephyr activées et valeurs des options
├── boards/xiao_ble.overlay   câblage : écran, boutons, batterie, chargeur
├── src/
│   ├── main.c                démarrage et boucle d'événements
│   ├── events.c              file d'événements
│   ├── inputs.c              Bluetooth et boutons -> événements
│   ├── boards.c              panneaux reçus, panneau affiché
│   ├── clock.c               horloge locale
│   ├── view.c                ce que l'écran doit montrer
│   ├── transit/              lecture du message PC3, minutes restantes
│   ├── screen/               affichage : pages, logos, icônes, jauge
│   ├── power/                veille, batterie, chargeur
│   └── ble/                  connexion, annonce, notifications ANCS, heure
├── lib/ancs_client/          client ANCS du SDK, messages jusqu'à 256 octets
└── lib/ssd16xx/              driver d'écran de Zephyr, avec veille entre deux rafraîchissements
```

## Câblage (prototype, écran Waveshare 2.13" V4)

| Écran | XIAO |
|---|---|
| VCC | 3V3 |
| GND | GND |
| DIN | D10 |
| CLK | D8 |
| CS | D3 |
| DC | D2 |
| RST | D1 |
| BUSY | D0 |

Boutons entre la broche et GND : suivant sur D4, précédent sur D5.
Batterie LiPo sur les pastilles BAT+ / BAT- sous la XIAO.

Le PCB (`materiel/pcb/`) relie l'écran et les boutons aux mêmes broches ; seul
l'écran change (GDEY0213B74 sur nappe, au lieu du module Waveshare).
## Installer le SDK

Avec VS Code / VSCodium : extension « nRF Connect for VS Code », puis
*Manage SDKs* → *Install SDK* → **v3.4.3**.

En ligne de commande, avec nRF Util (à télécharger sur le site de Nordic) :

```bash
nrfutil install sdk-manager
nrfutil sdk-manager install v3.4.3
```

## Compiler

### Avec VS Code / VSCodium

Panneau nRF Connect → *Applications* → `firmware` → *Add build configuration* :

- SDK et toolchain : **v3.4.3**
- Board target : filtre **All**, puis `xiao_ble/nrf52840`
- *Generate and Build*

Résultat : `firmware/build/firmware/zephyr/zephyr.uf2`.

### En ligne de commande

Nécessite nRF Util dans le PATH. Celui de l'extension n'est pas accessible
depuis un terminal normal.

Depuis la racine du dépôt :

```bash
nrfutil sdk-manager toolchain launch --ncs-version v3.4.3 --shell
source ~/ncs/v3.4.3/zephyr/zephyr-env.sh
west build -p -b xiao_ble firmware
```

Résultat : `build/firmware/zephyr/zephyr.uf2`.

## Flasher

1. Brancher la XIAO en USB-C.
2. Appuyer deux fois rapidement sur son bouton reset : un disque USB
   apparaît.
3. Copier le firmware dessus :

   ```bash
   cp build/firmware/zephyr/zephyr.uf2 /run/media/$USER/XIAO-SENSE/
   sync
   ```

La XIAO redémarre seule. Le firmware n'a ni logs ni port série : après le
flash, elle n'apparaît plus en USB.

## Appairer l'iPhone

1. App **Bark** installée et reliée au bark-server ; Réglages → Notifications
   → Bark : seulement « Centre de notifications ».
2. Réglages → Bluetooth → **PorteCle** : accepter l'appairage, puis
   autoriser l'affichage des notifications.
3. Choisir ses panneaux dans la page web.

## Logs

Dans `prj.conf`, remplacer le bloc `CONFIG_LOG=n` ... `CONFIG_USB_DEVICE_STACK_NEXT=n`
par `CONFIG_LOG=y`, recompiler et flasher. La XIAO apparaît alors comme un
port série (`/dev/ttyACM0`).

## Options

| Option | Défaut | Rôle |
|---|---|---|
| `CONFIG_APP_FULL_REFRESH_EVERY` | `15` | rafraîchissement complet toutes les N mises à jour |
| `CONFIG_APP_NIGHT_START` / `_END` | `0` / `600` | nuit de 00:00 à 06:00 (HHMM) |
| `CONFIG_APP_STALE_TIMEOUT_SEC` | `420` | sans message depuis 7 min : nuage barré à la place de l'heure |
| `CONFIG_APP_PAYLOAD_MAX_LEN` | `256` | taille max d'un message |
