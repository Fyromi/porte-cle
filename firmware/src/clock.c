#include "clock.h"

#include <stdio.h>

#include <zephyr/kernel.h>

/* Un message en retard de plus d'une minute ne fait pas reculer l'horloge */
#define MAX_LATE_SEC 60 // au-delà, c'est une vieille notif restée sur l'iPhone

/* Heure du jour (en ms) = base_ms + temps écoulé depuis base_uptime_ms */
static int64_t base_ms;
static int64_t base_uptime_ms;
static bool synced;

static int64_t now_ms(void)
{
	return (base_ms + k_uptime_get() - base_uptime_ms) % (CLOCK_SEC_PER_DAY * 1000LL);
}

static void set(int32_t sec_of_day)
{
	base_ms = sec_of_day * 1000LL;
	base_uptime_ms = k_uptime_get();
}

void clock_sync(int32_t sec_of_day)
{
	/* Retard du message sur notre horloge, minuit compris */
	int32_t late = (clock_now() - sec_of_day + CLOCK_SEC_PER_DAY) % CLOCK_SEC_PER_DAY;

	if (synced && late > MAX_LATE_SEC && late < CLOCK_SEC_PER_DAY / 2) {
		return;
	}

	set(sec_of_day);
	synced = true;
}

void clock_set_exact(int32_t sec_of_day)
{
	set(sec_of_day);
	synced = true;
}

int32_t clock_now(void)
{
	return (int32_t)(now_ms() / 1000);
}

void clock_format(char *buf, size_t size)
{
	int32_t now = clock_now();

	snprintf(buf, size, "%02d:%02d", (int)(now / 3600), (int)(now / 60 % 60));
}

int32_t clock_hhmm_to_minutes(uint16_t hhmm)
{
	return hhmm / 100 * 60 + hhmm % 100;
}

bool clock_in_window(uint16_t start_hhmm, uint16_t end_hhmm)
{
	int32_t now = clock_now() / 60;
	int32_t start = clock_hhmm_to_minutes(start_hhmm);
	int32_t end = clock_hhmm_to_minutes(end_hhmm);

	if (start <= end) {
		return now >= start && now < end;
	}

	/* La fenêtre passe minuit (ex. 23:00 -> 05:00) */
	return now >= start || now < end;
}

int32_t clock_ms_to_next_minute(void)
{
	return 60000 - (int32_t)(now_ms() % 60000);
}
