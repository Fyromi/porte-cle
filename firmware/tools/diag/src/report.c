#include "report.h"

#include <stdarg.h>
#include <stdio.h>

#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(report, LOG_LEVEL_INF);

#define MAX_FAILURES 16

static const char *failed[MAX_FAILURES];
static int failures;
static int total;

void report(const char *name, bool ok, const char *fmt, ...)
{
	char detail[96];
	va_list args;

	va_start(args, fmt);
	vsnprintf(detail, sizeof(detail), fmt, args);
	va_end(args);

	total++;
	if (ok) {
		LOG_INF("[ OK ]  %s : %s", name, detail);
		return;
	}

	LOG_ERR("[ECHEC] %s : %s", name, detail);
	if (failures < MAX_FAILURES) {
		failed[failures] = name;
	}
	failures++;
}

int report_total(void)
{
	return total;
}

int report_failures(void)
{
	return failures;
}

const char *report_failure(int i)
{
	return (i < failures && i < MAX_FAILURES) ? failed[i] : "";
}
