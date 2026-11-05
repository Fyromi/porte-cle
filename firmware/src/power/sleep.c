#include "sleep.h"

#include <zephyr/device.h>
#include <zephyr/logging/log.h>
#include <zephyr/pm/device.h>

LOG_MODULE_REGISTER(sleep, CONFIG_APP_LOG_LEVEL);

/* Flash externe de la XIAO (2 Mo, inutilisée) */
#define EXT_FLASH_NODE DT_NODELABEL(p25q16h)

/* Le driver ne met pas la flash en veille profonde de lui-même : on le demande */
static void suspend_ext_flash(void)
{
#if DT_NODE_HAS_STATUS_OKAY(EXT_FLASH_NODE)
	const struct device *flash = DEVICE_DT_GET(EXT_FLASH_NODE);
	int err;

	if (!device_is_ready(flash)) {
		return;
	}

	err = pm_device_action_run(flash, PM_DEVICE_ACTION_SUSPEND);
	if (err && err != -EALREADY) {
		LOG_WRN("Veille de la flash externe impossible (err %d)", err);
	}
#endif
}

void sleep_unused_parts(void)
{
	if (IS_ENABLED(CONFIG_PM_DEVICE)) {
		suspend_ext_flash();
	}
}
