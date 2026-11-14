/*
 * Affichage sur l'écran e-ink avec le "character framebuffer" (CFB) de Zephyr :
 * screen.c dessine en mémoire, puis cfb_framebuffer_finalize() envoie l'image
 * complète à l'écran en une fois.
 */

#include "ui.h"
#include "draw.h"
#include "notice.h"
#include "screen.h"

#include <stdio.h>
#include <string.h>

#include <zephyr/device.h>
#include <zephyr/display/cfb.h>
#include <zephyr/drivers/display.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(ui, CONFIG_APP_LOG_LEVEL);

static const struct device *const display = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));

/* Résumé du dernier écran affiché, pour ne pas rafraîchir pour rien */
static char last_frame[128];
static unsigned int updates_since_full;

static void frame_key(const struct ui_view *view, char *buf, size_t size)
{
	const struct transit_fav *fav = view->fav;

	if (view->charging || view->forgotten) {
		snprintf(buf, size, view->charging ? "charging" : "forgotten");
		return;
	}

	if (fav == NULL) {
		snprintf(buf, size, "empty|%d|%d", view->empty_list, view->connected);
		return;
	}

	if (view->night) {
		snprintf(buf, size, "night");
		return;
	}

	snprintf(buf, size, "%s|%s|%s|%d|%d|%d|%s|%d", fav->line, fav->direction, fav->stop,
		 view->next_min[0], view->next_min[1], view->connected,
		 view->stale ? "" : view->time, view->battery);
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

static int  refresh(void)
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

int ui_render(const struct ui_view *view)
{
	char key[sizeof(last_frame)];
	int err;

	frame_key(view, key, sizeof(key));
	if (strcmp(key, last_frame) == 0) {
		return 0;
	}

	screen_draw(view);

	err = refresh();
	if (err) {
		LOG_ERR("Écriture écran impossible (err %d)", err);
		return err;
	}

	memcpy(last_frame, key, sizeof(last_frame));
	return 0;
}

int ui_render_text(const char *text)
{
	cfb_framebuffer_clear(display, false);
	notice_text(text);

	/* Le prochain écran normal sera forcément redessiné */
	last_frame[0] = '\0';
	return refresh();
}

static int set_pixel_format(void)
{
	if (display_set_pixel_format(display, PIXEL_FORMAT_MONO10) == 0 ||
	    display_set_pixel_format(display, PIXEL_FORMAT_MONO01) == 0) {
		return 0;
	}

	return -ENOTSUP;
}

int ui_init(void)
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
