cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(diag)

target_sources(app PRIVATE
	src/main.c
	src/report.c
	src/test_screen.c
	src/test_power.c
	src/test_board.c
	src/test_radio.c
	src/test_buttons.c
)
