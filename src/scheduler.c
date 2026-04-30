#include "scheduler.h"
#include "db.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static schedule_t *scheds = NULL;
static int schedule_count = 0;

static time_t next_wakeup = 0; // temp

static int determine_next_run(const char *expr) { return time(NULL) + 60; }

static int retrieve_schedules()
{
    if (scheds)
    {
        free(scheds);
        scheds = NULL;
    }
    if (db_load_schedules(&scheds, &schedule_count) != 0)
    {
        fprintf(stderr, "scheduler: failed to load schedules from db\n");
        return 1;
    }
    for (int i = 0; i < schedule_count; i++)
    {
        if (scheds[i].next_run == 0)
        {
            scheds[i].next_run = determine_next_run(scheds[i].expression);
            db_update_schedule(&scheds[i]);
        }
    }
    return 0;
}

int sched_tick();
void sched_sleep();
