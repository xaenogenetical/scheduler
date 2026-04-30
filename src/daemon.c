#include "daemon.h"
#include "db.h"
#include "ipc.h"
#include "scheduler.h"

int daemon_run()
{
    // set up services from other files
    if (db_init())
        return 1;
    if (ipc_init())
        return 1;
    if (sched_init())
        return 1;

    while (1)
    {
        sched_tick();
        ipc_poll();
        sched_sleep();
    }
    return 0;
}
