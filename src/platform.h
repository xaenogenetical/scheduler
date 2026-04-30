#ifndef PLATFORM_H
#define PLATFORM_H

#include <time.h>

void platform_sleep_until(time_t t);
int platform_daemonize(void);

#endif
