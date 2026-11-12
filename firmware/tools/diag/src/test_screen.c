/*
 * Écran : d'abord ses fils, avec des commandes envoyées directement au
 * contrôleur (le driver n'est pas encore démarré), puis l'affichage.
 *
 * Le test des fils s'appuie sur BUSY, que le contrôleur SSD1680 met à l'état
 * haut quand il est occupé ou en veille profonde, et bas au repos :
 *   1. au repos, BUSY doit être bas malgré le pull-up interne : le fil BUSY
 *      est relié ;
 *   2. commande « veille profonde » : BUSY doit passer haut malgré le
 *      pull-down : la commande est arrivée (DIN, CLK, CS, DC) ;
 *   3. reset matériel : seul moyen de sortir de veille, BUSY redescend : RST.
 */

#include "report.h"
#include "tests.h"

#include <stdio.h>
#include <string.h>

#include <zephyr/device.h>
#include <zephyr/display/cfb.h>
#include <zephyr/drivers/display.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/mipi_dbi.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(screen, LOG_LEVEL_INF);

#define EPAPER DT_NODELABEL(epaper)
#define WIDTH  DT_PROP(EPAPER, width)
#define HEIGHT DT_PROP(EPAPER, height)

#define CMD_DEEP_SLEEP    0x10
#define DEEP_SLEEP_MODE_1 0x01
#define RESET_MS          10

#define LOOK_SEC   8
#define FONT_HEIGHT 16
#define TEXT_X     12

static const struct device *const display = DEVICE_DT_GET(EPAPER);
static const struct device *const dbi_bus = DEVICE_DT_GET(DT_PARENT(EPAPER));
static const struct gpio_dt_spec busy = GPIO_DT_SPEC_GET(EPAPER, busy_gpios);
static const struct mipi_dbi_config dbi_config = {
	.mode = MIPI_DBI_MODE_SPI_4WIRE,
	.config = MIPI_DBI_SPI_CONFIG_DT(EPAPER, SPI_OP_MODE_MASTER | SPI_WORD_SET(8), 0),
};

static uint8_t frame[WIDTH * HEIGHT / 8];
static bool started;

/* ---- Fils ---- */

static void busy_set_pull(gpio_flags_t pull)
{
	gpio_pin_configure_dt(&busy, GPIO_INPUT | pull);
	k_busy_wait(100);
}

/* Attend que BUSY vaille level, au plus timeout_ms */
static bool busy_wait_for(int level, int timeout_ms)
{
	for (int t = 0; t < timeout_ms; t++) {
		if (gpio_pin_get_dt(&busy) == level) {
			return true;
		}
		k_msleep(1);
	}

	return gpio_pin_get_dt(&busy) == level;
}

/* Reset matériel (RST), puis le temps que le contrôleur redémarre */
static void hard_reset(void)
{
	mipi_dbi_reset(dbi_bus, RESET_MS);
	k_msleep(RESET_MS);
}

static bool send_deep_sleep(void)
{
	const uint8_t mode = DEEP_SLEEP_MODE_1;
	int err = mipi_dbi_command_write(dbi_bus, &dbi_config, CMD_DEEP_SLEEP, &mode, 1);

	mipi_dbi_release(dbi_bus, &dbi_config);
	return err == 0;
}

bool test_screen_wires(void)
{
	bool idle;
	bool asleep;
	bool woke;

	if (!device_is_ready(dbi_bus) || !gpio_is_ready_dt(&busy)) {
		report("Ecran : bus SPI", false, "driver SPI pas pret");
		return false;
	}

	busy_set_pull(GPIO_PULL_UP);
	hard_reset();
	idle = busy_wait_for(0, 200);
	report("Ecran : fil BUSY", idle, idle ? "relie (D0)" :
	       "reste haut : fil BUSY (D0) debranche ou mal place ?");
	if (!idle) {
		return false;
	}

	busy_set_pull(GPIO_PULL_DOWN);
	asleep = send_deep_sleep() && busy_wait_for(1, 100);
	report("Ecran : fils SPI", asleep, asleep ? "commande recue (DIN D10, CLK D8, CS D3, DC D2)" :
	       "commande ignoree : DIN (D10), CLK (D8), CS (D3) ou DC (D2) ?");

	hard_reset();
	woke = busy_wait_for(0, 200);
	if (asleep) {
		report("Ecran : fil RST", woke, woke ? "l'ecran redemarre (D1)" :
		       "l'ecran reste en veille : fil RST (D1) ?");
	}

	busy_set_pull(0);
	return asleep && woke;
}

/* ---- Affichage ---- */

static int start_display(void)
{
	int count;

	if (device_init(display) != 0 ||
	    (display_set_pixel_format(display, PIXEL_FORMAT_MONO10) != 0 &&
	     display_set_pixel_format(display, PIXEL_FORMAT_MONO01) != 0) ||
	    cfb_framebuffer_init(display) != 0) {
		return -EIO;
	}

	count = cfb_get_numof_fonts(display);
	for (int i = 0; i < count; i++) {
		uint8_t w;
		uint8_t h;

		if (cfb_get_font_size(display, i, &w, &h) == 0 && h == FONT_HEIGHT) {
			cfb_framebuffer_set_font(display, i);
			return 0;
		}
	}

	return -ENOENT;
}

static void fill(bool black)
{
	struct display_capabilities caps;

	display_get_capabilities(display, &caps);
	/* MONO10 : bit à 1 = noir ; MONO01 : l'inverse */
	memset(frame, (black == (caps.current_pixel_format == PIXEL_FORMAT_MONO10)) ? 0xff : 0x00,
	       sizeof(frame));
}

/* Rafraîchissement complet de frame ; durée mesurée sur BUSY (ms), -1 si erreur */
static int refresh_full_frame(void)
{
	const struct display_buffer_descriptor desc = {
		.buf_size = sizeof(frame), .width = WIDTH, .height = HEIGHT, .pitch = WIDTH,
	};
	int64_t start;

	display_blanking_on(display);
	if (display_write(display, 0, 0, &desc, frame) != 0) {
		return -1;
	}

	/* blanking_off lance le rafraîchissement et rend la main sans attendre */
	start = k_uptime_get();
	display_blanking_off(display);
	return busy_wait_for(0, 10000) ? (int)(k_uptime_get() - start) : -1;
}

/* Rafraîchissement partiel du texte du CFB : le driver attend la fin (BUSY) */
static int refresh_partial_cfb(void)
{
	int64_t start = k_uptime_get();

	return cfb_framebuffer_finalize(display) == 0 ? (int)(k_uptime_get() - start) : -1;
}

static void draw_border_test(void)
{
	const struct cfb_position top_left = {0, 0};
	const struct cfb_position bottom_right = {WIDTH - 1, HEIGHT - 1};

	cfb_framebuffer_clear(display, false);
	cfb_draw_rect(display, &top_left, &bottom_right);
	cfb_draw_text(display, "Cadre : quels bords", TEXT_X, 40);
	cfb_draw_text(display, "sont visibles ?", TEXT_X, 60);
}

bool test_screen_display(void)
{
	int ms;

	if (start_display() != 0) {
		report("Ecran : driver", false, "demarrage du driver impossible");
		return false;
	}
	started = true;

	LOG_INF(">>> Ecran tout NOIR (%d s) : la bande du haut est-elle noire aussi ?",
		LOOK_SEC);
	fill(true);
	ms = refresh_full_frame();
	report("Ecran : refresh complet", ms >= 500 && ms < 8000,
	       "%d ms (attendu 1 a 4 s ; -1 = BUSY reste haut)", ms);
	k_sleep(K_SECONDS(LOOK_SEC));

	LOG_INF(">>> Ecran tout BLANC : la bande du haut a-t-elle disparu ?");
	fill(false);
	(void)refresh_full_frame();
	k_sleep(K_SECONDS(LOOK_SEC));

	LOG_INF(">>> Cadre noir sur les 4 bords : note les bords visibles");
	draw_border_test();
	ms = refresh_partial_cfb();
	report("Ecran : refresh partiel", ms >= 300 && ms < 3000,
	       "%d ms (attendu ~650 ; quelques ms = BUSY pas vu)", ms);
	k_sleep(K_SECONDS(LOOK_SEC));
	return true;
}

void screen_message(const char *line1, const char *line2)
{
	if (!started) {
		return;
	}

	cfb_framebuffer_clear(display, false);
	cfb_draw_text(display, line1, TEXT_X, 40);
	cfb_draw_text(display, line2, TEXT_X, 60);
	(void)refresh_partial_cfb();
}

void screen_summary(void)
{
	char title[32];
	int failures = report_failures();

	if (!started) {
		return;
	}

	if (failures) {
		snprintf(title, sizeof(title), "%d probleme(s) :", failures);
	} else {
		snprintf(title, sizeof(title), "Tout est OK (%d/%d)", report_total(),
			 report_total());
	}
	cfb_framebuffer_clear(display, false);
	cfb_draw_text(display, title, TEXT_X, 14);
	for (int i = 0; i < failures && i < 4; i++) {
		cfb_draw_text(display, report_failure(i), TEXT_X, 34 + 18 * i);
	}
	cfb_draw_text(display, "Suivant : relancer", TEXT_X, 100);

	display_blanking_on(display);
	(void)cfb_framebuffer_finalize(display);
	display_blanking_off(display);
}
