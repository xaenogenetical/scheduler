#include "db.h"
#include "../third_party/sqlite3.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static sqlite3 *db_inst = NULL;

static const char *TABLE_SETUP_QUERY =
    "CREATE TABLE IF NOT EXISTS schedules ("
    "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "  command TEXT NOT NULL,"
    "  expression TEXT NOT NULL,"
    "  next_run INTEGER,"
    "  enabled INTEGER NOT NULL"
    ");"
    "CREATE TABLE IF NOT EXISTS runs ("
    "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "  schedule_id INTEGER,"
    "  start_time INTEGER,"
    "  end_time INTEGER,"
    "  exit_code INTEGER,"
    "  stdout_log TEXT,"
    "  stderr_log TEXT,"
    "  FOREIGN KEY (schedule_id) REFERENCES schedules(id)"
    ");";

int db_init()
{
    int status = sqlite3_open("scheduler.db", &db_inst);
    if (status != SQLITE_OK)
    {
        fprintf(stderr, "Failed to open SQLite Connection: %s\n",
                sqlite3_errmsg(db_inst));
        return 1;
    }

    char *err = NULL;
    status = sqlite3_exec(db_inst, TABLE_SETUP_QUERY, NULL, NULL, &err);
    if (status != SQLITE_OK)
    {
        fprintf(stderr, "Error creating tables for DB: %s\n",
                sqlite3_errmsg(db_inst));
        sqlite3_free(&err);
        return 1;
    }
    return 0;
}

int db_load_schedules(schedule_t **out, int *count)
{
    const char *query = "SELECT id, command, expression, next_run, enabled "
                        "FROM schedules;";
    sqlite3_stmt *stmt;

    int status = sqlite3_prepare_v2(db_inst, query, -1, &stmt, NULL);

    if (status != SQLITE_OK)
        return 1;

    int cap = 16;
    int n = 0;
    schedule_t *array = malloc(sizeof(schedule_t) * cap);
    if (!array)
        return 1;
    while ((status = sqlite3_step(stmt)) == SQLITE_OK)
    {
        if (n >= cap)
        { // minimize memory footprint
            cap *= 2;
            array = reallocarray(array, cap, sizeof(schedule_t));
            if (!array)
                return 1;
        }

        schedule_t *s = &array[n++];
        s->id = sqlite3_column_int(stmt, 0);
        strncpy(s->command, (const char *)sqlite3_column_text(stmt, 1),
                sizeof(s->command));
        strncpy(s->expression, (const char *)sqlite3_column_text(stmt, 2),
                sizeof(s->expression));
        s->next_run = sqlite3_column_int64(stmt, 3);
        s->enabled = sqlite3_column_int(stmt, 4);
    }
    sqlite3_finalize(stmt);
    *out = array;
    *count = n;
    return 0;
}

int db_insert_schedule(const char *cmd, const char *expr, int enabled,
                       int *out_id)
{
    const char *query =
        "INSERT INTO schedules (command, expression, enabled) VALUES (?, ?, ?)";
    sqlite3_stmt *stmt;

    int status = sqlite3_prepare_v2(db_inst, query, -1, &stmt, NULL);
    if (status != SQLITE_OK)
    {
        fprintf(stderr, "Error entering schedule into DB: %s\n",
                sqlite3_errmsg(db_inst));
        return 1;
    }
    sqlite3_bind_text(stmt, 1, cmd, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, expr, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, enabled);

    status = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (status != SQLITE_OK)
        return 1;

    *out_id = sqlite3_last_insert_rowid(db_inst);

    return 0;
}
