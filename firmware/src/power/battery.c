#include "battery.h"
#include "clock.h"

#include <errno.h>

#include <zephyr/bluetooth/services/bas.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

LOG_MODULE_REGISTER(battery, CONFIG_APP_LOG_LEVEL);

/* Deuxième mesure du jour (HHMM) : milieu de la journée active, de 06:00 à 00:00 ;
 * la première est à la fin de la nuit */
#define AFTERNOON 1500 // 15 h : à mi-chemin entre 6 h et minuit

static const struct device *const vbatt = DEVICE_DT_GET(DT_NODELABEL(vbatt));

static int8_t percent = BATTERY_UNKNOWN;
static int32_t measured_minute = -1;
static bool charging;
static bool charge_ended;

/* Décharge typique d'une LiPo : tension (mV) -> pourcentage, du plus chargé au plus vide */
static const struct {
	uint16_t mv;
	uint8_t percent;
} curve[] = {
	{4200, 100}, {4100, 90}, {4000, 80}, {3900, 65}, {3800, 50}, {3750, 40},
	{3700, 30},  {3650, 20}, {3600, 10}, {3500, 5},  {3300, 0},
};

static int8_t percent_from_mv(int mv)
{
	if (mv >= curve[0].mv) {
		return 100;
	}

	for (size_t i = 1; i < ARRAY_SIZE(curve); i++) {
		if (mv >= curve[i].mv) {
			/* Entre deux points de la courbe : proportionnel */
			return curve[i].percent + (mv - curve[i].mv) *
				(curve[i - 1].percent - curve[i].percent) /
				(curve[i - 1].mv - curve[i].mv);
		}
	}

	return 0;
}

static bool is_measure_time(int32_t minute)
{
	return minute == clock_hhmm_to_minutes(CONFIG_APP_NIGHT_END) ||
	       minute == clock_hhmm_to_minutes(AFTERNOON);
}

/* Faut-il mesurer maintenant (minute = minutes depuis minuit) ? */
static bool measure_due(int32_t minute)
{
	if (charging) {
		return false;
	}

	if (charge_ended || percent == BATTERY_UNKNOWN) {
		return true;
	}

	/* Une seule mesure par heure visée */
	return minute != measured_minute && is_measure_time(minute);
}

static int measure_mv(void)
{
	struct sensor_value volts;

	if (!device_is_ready(vbatt) || sensor_sample_fetch(vbatt) != 0 ||
	    sensor_channel_get(vbatt, SENSOR_CHAN_VOLTAGE, &volts) != 0) {
		LOG_WRN("Mesure de la batterie impossible");
		return -EIO;
	}

	return volts.val1 * 1000 + volts.val2 / 1000;
}

int8_t battery_percent(void)
{
	int32_t minute = clock_now() / 60; // mauvaise gestion de l'heure ici, ton module devrait completement en etre independant et avoir sa propre gestion du temps.
	int mv;

	if (!measure_due(minute)) { // une state machine interne a ce module ameliorerait la gestion de ton module battery
		return percent; // pas de return au milieu de la fonction
	}

	measured_minute = minute;
	charge_ended = false;
	mv = measure_mv();
	if (mv >= 0) {
		percent = percent_from_mv(mv);
		LOG_INF("Batterie : %d mV, %d %%", mv, percent);
		bt_bas_set_battery_level(percent);
	}
	// heu il se passe quoi en cas de mv < 0 ? tu acceptes la condition sans rien faire ? Si ca arrive c'est qu'il y a un probleme, hardware, software ou autre mais qui necessite une attention particuliere.

	return percent;
}

void battery_set_charging(bool now_charging)
{
	if (charging && !now_charging) {
		charge_ended = true;
	}

	charging = now_charging;
}
