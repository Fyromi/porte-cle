#include "advertising.h"
#include "ancs_client.h"

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(advertising, CONFIG_APP_LOG_LEVEL);

#define DEVICE_NAME     CONFIG_BT_DEVICE_NAME
#define DEVICE_NAME_LEN (sizeof(DEVICE_NAME) - 1)

/* Intervalles en unités de 0,625 ms, valeurs conseillées par Apple */
#define FAST_INTERVAL 32   // 20 ms : l'iPhone retrouve le porte-clé tout de suite
#define SLOW_INTERVAL 1636 // 1022,5 ms : un des intervalles lents qu'Apple recommande

#define FAST_DURATION K_SECONDS(30) // Apple conseille 30 s en rapide avant de ralentir
#define RETRY_DELAY   K_SECONDS(1) // le temps que l'ancienne connexion soit libérée

/* L'annonce indique qu'on cherche le service ANCS de l'iPhone */
static const struct bt_data ad[] = {
	BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
	BT_DATA_BYTES(BT_DATA_SOLICIT128, BT_UUID_ANCS_VAL),
};

static const struct bt_data sd[] = {
	BT_DATA(BT_DATA_NAME_COMPLETE, DEVICE_NAME, DEVICE_NAME_LEN),
};

static const struct bt_le_adv_param fast_param =
	BT_LE_ADV_PARAM_INIT(BT_LE_ADV_OPT_CONN, FAST_INTERVAL, FAST_INTERVAL, NULL);
static const struct bt_le_adv_param slow_param =
	BT_LE_ADV_PARAM_INIT(BT_LE_ADV_OPT_CONN, SLOW_INTERVAL, SLOW_INTERVAL, NULL);

static atomic_t fast;
static atomic_t connected;

static struct k_work_delayable start_work;
static struct k_work_delayable slow_work;

static void start_handler(struct k_work *work)
{
	bool is_fast = atomic_get(&fast);
	int err;

	if (atomic_get(&connected)) {
		return;
	}

	err = bt_le_adv_start(is_fast ? &fast_param : &slow_param, ad, ARRAY_SIZE(ad), sd,
			      ARRAY_SIZE(sd));
	if (err && err != -EALREADY) {
		/* Ex. objet connexion pas encore libéré après une déconnexion */
		LOG_WRN("Annonce impossible (err %d), nouvel essai", err);
		k_work_reschedule(&start_work, RETRY_DELAY);
		return;
	}

	if (is_fast && !err) {
		k_work_reschedule(&slow_work, FAST_DURATION);
	}
	LOG_INF("Annonce %s (nom : %s)", is_fast ? "rapide" : "lente", DEVICE_NAME);
}

static void slow_handler(struct k_work *work)
{
	atomic_set(&fast, false);
	bt_le_adv_stop();
	k_work_reschedule(&start_work, K_NO_WAIT);
}

void advertising_init(void)
{
	k_work_init_delayable(&start_work, start_handler);
	k_work_init_delayable(&slow_work, slow_handler);
}

void advertising_start(void)
{
	atomic_set(&connected, false);
	atomic_set(&fast, true);
	k_work_reschedule(&start_work, K_NO_WAIT);
}

/* Relance l'annonce dans le mode en cours (rapide ou lent) */
void advertising_resume(void)
{
	k_work_reschedule(&start_work, K_NO_WAIT);
}

void advertising_connected(void)
{
	atomic_set(&connected, true);
	k_work_cancel_delayable(&start_work);
	k_work_cancel_delayable(&slow_work);
}
