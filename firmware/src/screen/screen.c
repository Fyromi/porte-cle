/*
 * Affichage sur l'écran e-ink avec le "character framebuffer" (CFB) de Zephyr :
 * page.c dessine en mémoire, puis cfb_framebuffer_finalize() envoie l'image
 * complète à l'écran en une fois.
 */

#include "screen.h"
#include "draw.h"
#include "page.h"

#include <stdio.h>
#include <string.h>

#include <zephyr/device.h>
#include <zephyr/display/cfb.h>
#include <zephyr/drivers/display.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(screen, CONFIG_APP_LOG_LEVEL);

static const struct device *const display = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));

/* Résumé du dernier écran affiché, pour ne pas rafraîchir pour rien */
static char last_frame[128];
static unsigned int updates_since_full;

/* Tout ce qui est dessiné sur la page, et rien d'autre (voir page_draw) */
static void frame_key(const struct screen_view *view, char *buf, size_t size)
{
	const struct transit_board *board = view->board;
	enum page_kind kind = page_kind(view);
	enum page_status status;

	if (kind == PAGE_WAITING) {
		snprintf(buf, size, "%d|%d|%d", kind, view->empty_list, view->connected);
		return;
	}

	if (kind != PAGE_DEPARTURES) {
		snprintf(buf, size, "%d", kind);
		return;
	}

	/* L'heure ne compte que si elle est affichée (pas d'icône à sa place) */
	status = page_status(view);
	snprintf(buf, size, "%d|%s|%s|%s|%d|%d|%d|%s|%d", kind, board->line, board->direction,
		 board->stop, view->next_min[0], view->next_min[1], status,
		 status == STATUS_TIME ? view->time : "", view->battery);
}

/*
 * Rafraîchissement partiel (rapide) la plupart du temps, complet de temps en
 * temps pour effacer les traces. Driver ssd16xx : écrire avec le "blanking"
 * actif puis le désactiver = rafraîchissement complet.
 */
static int send_frame(bool full)
{
	int err;

	if (full) {
		display_blanking_on(display);
	}

	err = cfb_framebuffer_finalize(display);

	if (full) {
		display_blanking_off(display);
	}

	return err;
}

static int refresh(void)
{
	bool full = updates_since_full >= CONFIG_APP_FULL_REFRESH_EVERY;
	int64_t start_ms = k_uptime_get();
	int err = send_frame(full);

	updates_since_full = full ? 0 : updates_since_full + 1;

	/*
	 * Partiel comme complet, le driver attend la fin du rafraîchissement
	 * (fil BUSY) avant de mettre l'écran en veille : ~700 ms pour un
	 * partiel, quelques secondes pour un complet.
	 */
	LOG_DBG("Écran mis à jour (%s, %lld ms)", full ? "complet" : "partiel",
		k_uptime_get() - start_ms);
	return err;
}

int screen_render(const struct screen_view *view)
{
	char key[sizeof(last_frame)];
	int err;

	frame_key(view, key, sizeof(key));
	if (strcmp(key, last_frame) == 0) {
		return 0;
	}

	page_draw(view);

	err = refresh();
	if (err) {
		LOG_ERR("Écriture écran impossible (err %d)", err);
		return err;
	}

	memcpy(last_frame, key, sizeof(last_frame));
	return 0;
}

static int set_pixel_format(void)
{
	if (display_set_pixel_format(display, PIXEL_FORMAT_MONO10) == 0 ||
	    display_set_pixel_format(display, PIXEL_FORMAT_MONO01) == 0) {
		return 0;
	}

	return -ENOTSUP;
}

int screen_init(void)
{
	int err;

	if (!device_is_ready(display)) {
		return -ENODEV;
	}

	err = set_pixel_format();
	if (!err) {
		err = cfb_framebuffer_init(display);
	}
	if (!err) {
		err = draw_init();
	}

	/* Le premier affichage sera un rafraîchissement complet */
	updates_since_full = CONFIG_APP_FULL_REFRESH_EVERY;
	return err;
}
