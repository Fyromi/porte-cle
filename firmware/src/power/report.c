#include "report.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "battery.h"

#include <nrfx.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/util.h>

/* Un rapport par minute (un peu de marge : render() tombe pile à la minute) */
#define REPORT_PERIOD_MS (55 * 1000)

/* Coup d'œil à l'horloge rapide, 20 fois par seconde */
#define SAMPLE_PERIOD K_MSEC(50)

/* Largeur d'une ligne à l'écran (petite police) */
#define LINE_CHARS 24

/* Circuits internes du nRF52840 : registre ENABLE non nul = allumé */
static const struct {
	const char *name;
	volatile uint32_t *enable;
} parts[] = {
	{"USB", &NRF_USBD->ENABLE},     {"UART0", &NRF_UARTE0->ENABLE},
	{"UART1", &NRF_UARTE1->ENABLE}, {"SPI0", &NRF_SPIM0->ENABLE},
	{"SPI1", &NRF_SPIM1->ENABLE},   {"SPI2", &NRF_SPIM2->ENABLE},
	{"SPI3", &NRF_SPIM3->ENABLE},   {"QSPI", &NRF_QSPI->ENABLE},
	{"ADC", &NRF_SAADC->ENABLE},    {"PDM", &NRF_PDM->ENABLE},
	{"I2S", &NRF_I2S->ENABLE},      {"PWM0", &NRF_PWM0->ENABLE},
	{"PWM1", &NRF_PWM1->ENABLE},    {"PWM2", &NRF_PWM2->ENABLE},
	{"PWM3", &NRF_PWM3->ENABLE},    {"COMP", &NRF_COMP->ENABLE},
	{"LPCOMP", &NRF_LPCOMP->ENABLE}, {"QDEC", &NRF_QDEC->ENABLE},
};

static atomic_t samples;
static atomic_t hfxo_samples;
static k_thread_runtime_stats_t last_stats;
static int64_t last_ms;
static bool started;

/* Le quartz 32 MHz (HFXO) tourne-t-il ? Normal seulement pendant la radio */
static bool hfxo_running(void)
{
	uint32_t stat = NRF_CLOCK->HFCLKSTAT;

	return (stat & CLOCK_HFCLKSTAT_STATE_Msk) && (stat & CLOCK_HFCLKSTAT_SRC_Msk);
}

static void sample(struct k_timer *timer)
{
	atomic_inc(&samples);
	if (hfxo_running()) {
		atomic_inc(&hfxo_samples);
	}
}

K_TIMER_DEFINE(sample_timer, sample, NULL);

/* part / total en centièmes de pourcent (1234 = 12,34 %) */
static uint32_t hundredths(uint64_t part, uint64_t total)
{
	return total ? (uint32_t)(part * 10000 / total) : 0;
}

/* Part du temps où le processeur travaillait (le reste : il dormait) */
static uint32_t cpu_busy(void)
{
	k_thread_runtime_stats_t now;
	uint32_t busy;

	k_thread_runtime_stats_all_get(&now);
	busy = hundredths(now.total_cycles - last_stats.total_cycles,
			  now.execution_cycles - last_stats.execution_cycles);
	last_stats = now;
	return busy;
}

static uint32_t hfxo_share(void)
{
	return hundredths(atomic_clear(&hfxo_samples), atomic_clear(&samples));
}

/* Texte en cours d'écriture, jamais plus long que le tampon */
struct text {
	char *buf;
	size_t size;
	size_t len;
};

static void add(struct text *t, const char *fmt, ...)
{
	va_list args;
	int n;

	va_start(args, fmt);
	n = vsnprintf(t->buf + t->len, t->size - t->len, fmt, args);
	va_end(args);

	if (n > 0) {
		t->len = MIN(t->len + n, t->size - 1);
	}
}

static void find_link(struct bt_conn *conn, void *data)
{
	struct bt_conn_info *info = data;

	(void)bt_conn_get_info(conn, info);
}

/* "BLE 45.0 ms, lat. 30" ou "BLE non connecte" */
static void add_link(struct text *t)
{
	struct bt_conn_info info = {0};

	bt_conn_foreach(BT_CONN_TYPE_LE, find_link, &info);
	if (info.state != BT_CONN_STATE_CONNECTED) {
		add(t, "BLE non connecte\n");
		return;
	}

	add(t, "BLE %u.%u ms, lat. %u\n", info.le.interval_us / 1000,
	    (info.le.interval_us % 1000) / 100, info.le.latency);
}

/* "Allumes : SPI2 QSPI", sur plusieurs lignes si besoin */
static void add_parts(struct text *t)
{
	size_t line = strlen("Allumes :");

	add(t, "Allumes :");
	for (size_t i = 0; i < ARRAY_SIZE(parts); i++) {
		size_t word = strlen(parts[i].name) + 1;

		if (*parts[i].enable == 0) {
			continue;
		}

		if (line + word > LINE_CHARS) {
			add(t, "\n");
			line = 0;
		}
		add(t, " %s", parts[i].name);
		line += word;
	}
}

static void format_report(char *buf, size_t size)
{
	struct text t = {.buf = buf, .size = size};
	uint32_t cpu = cpu_busy();
	uint32_t hfxo = hfxo_share();

	buf[0] = '\0';
	add(&t, "CPU actif   %u.%02u %%\n", cpu / 100, cpu % 100);
	add(&t, "HFXO        %u.%02u %%\n", hfxo / 100, hfxo % 100);
	add(&t, "DC/DC       %s\n", NRF_POWER->DCDCEN ? "oui" : "NON");
	add(&t, "Batterie    %d mV\n", battery_read_mv());
	add_link(&t);
	add_parts(&t);
}

void power_report_init(void)
{
	k_thread_runtime_stats_all_get(&last_stats);
	last_ms = k_uptime_get();
	k_timer_start(&sample_timer, SAMPLE_PERIOD, SAMPLE_PERIOD);
}

bool power_report_take(char *buf, size_t size)
{
	int64_t now = k_uptime_get();

	if (!started) {
		started = true;
		snprintf(buf, size, "Diagnostic conso\n\nPremier resultat\ndans 1 a 2 min");
		return true;
	}

	if (now - last_ms < REPORT_PERIOD_MS) {
		return false;
	}

	last_ms = now;
	format_report(buf, size);
	return true;
}
