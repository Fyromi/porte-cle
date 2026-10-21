#include "ancs_queue.h"

#include <string.h>

static struct bt_ancs_evt_notif items[ANCS_QUEUE_SIZE];
static size_t count;

static bool contains(uint32_t uid)
{
	for (size_t i = 0; i < count; i++) {
		if (items[i].notif_uid == uid) {
			return true;
		}
	}

	return false;
}

void ancs_queue_clear(void)
{
	count = 0;
}

void ancs_queue_push(const struct bt_ancs_evt_notif *notif)
{
	if (contains(notif->notif_uid)) {
		return;
	}

	if (count == ANCS_QUEUE_SIZE) {
		return;
	}

	items[count++] = *notif;
}

bool ancs_queue_pop(struct bt_ancs_evt_notif *notif)
{
	if (count == 0) {
		return false;
	}

	*notif = items[0];
	memmove(&items[0], &items[1], (--count) * sizeof(items[0]));
	return true;
}
