cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(porte_cle)

target_include_directories(app PRIVATE src)

# Application : boucle d'événements, entrées, état, ce qu'il faut afficher
target_sources(app PRIVATE
	src/main.c
	src/events.c
	src/inputs.c
	src/boards.c
	src/clock.c
	src/view.c
)

# Alimentation : veille des composants inutilisés, batterie, chargeur
target_sources(app PRIVATE
	src/power/sleep.c
	src/power/battery.c
	src/power/charger.c
)

# Lecture des messages du serveur
target_sources(app PRIVATE
	src/transit/transit.c
	src/transit/text.c
	src/transit/departures.c
)

# Affichage e-ink
target_sources(app PRIVATE
	src/screen/screen.c
	src/screen/page.c
	src/screen/draw.c
	src/screen/shapes.c
	src/screen/logo.c
	src/screen/icons.c
	src/screen/gauge.c
	src/screen/notice.c
)

# Bluetooth : lien avec l'iPhone, annonce, notifications (ANCS), heure
target_sources(app PRIVATE
	src/ble/phone_link.c
	src/ble/advertising.c
	src/ble/phone_services.c
	src/ble/ancs_notif.c
	src/ble/ancs_cmd.c
	src/ble/ancs_queue.c
	src/ble/phone_time.c
)

# Copie modifiée du client ANCS du SDK (voir lib/ancs_client/ancs_client.h)
target_sources(app PRIVATE
	lib/ancs_client/ancs_client.c
	lib/ancs_client/ancs_attr_parser.c
	lib/ancs_client/ancs_app_attr_get.c
)
target_include_directories(app PRIVATE lib/ancs_client)

# Copie modifiée du driver d'écran Zephyr, avec veille (voir lib/ssd16xx/ssd16xx.c)
target_sources(app PRIVATE lib/ssd16xx/ssd16xx.c)
