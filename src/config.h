#ifndef CONFIG_H
#define CONFIG_H

typedef struct
{
    char db_path[512];
    int ipc_port;
} config;

int config_load(config *out);

#endif
