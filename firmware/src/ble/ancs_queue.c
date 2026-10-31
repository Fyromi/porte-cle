#include "ancs_queue.h"

#include <string.h>

static struct bt_ancs_evt_notif items[ANCS_QUEUE_SIZE];
static size_t count;

bool ancs_queue_contains(uint32_t uid)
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
	if (ancs_queue_contains(notif->notif_uid)) {
		return;
	}

	if (count == ANCS_QUEUE_SIZE) {
		/* Pleine : on oublie la plus ancienne, tout en bas */
		memmove(&items[0], &items[1], (count - 1) * sizeof(items[0]));
		count--;
	}

	items[count++] = *notif;
}

bool ancs_queue_pop(struct bt_ancs_evt_notif *notif)
{
	if (count == 0) {
		return false;
	}

	*notif = items[--count];
	return true;
}
