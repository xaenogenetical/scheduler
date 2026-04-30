#ifndef DB_H
#define DB_H

#include "scheduler.h"

int db_init(void);
int db_load_schedules(schedule_t **out, int *count);
int db_insert_schedule(const char *cmd, const char *expr, int enabled,
                       int *out_id);
int db_update_schedule(const schedule_t *s);
int db_delete_schedule(int id);
int db_insert_jobrun(int id, const char *out, const char *err, int exitcode,
                     long runtime_ms);

#endif
