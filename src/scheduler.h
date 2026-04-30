#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <time.h>

typedef struct schedule
{
    int id;
    char command[512];
    char expression[256];
    time_t next_run;
    int enabled;
} schedule_t;

int sched_init(void);
int sched_tick(void);
void sched_sleep(void);

int sched_add(const char *cmd, const char *expr);
int sched_remove(int id);
int sched_enable(int id, int enable);

#endif
