#ifndef JOBS_H
#define JOBS_H

typedef struct jobdata
{
    int exit_code;
    char *stdout_log;
    char *stderr_log;
    long runtime_ms;
} jobdata_t;

jobdata_t run_job(const char *cmd);

#endif
