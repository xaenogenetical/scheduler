#include <stdio.h>
#include <string.h>

#include "daemon.c"

int main(int argc, char **argv)
{
    if (argc > 1 && !strcmp(argv[1], "--daemon"))
        return daemon_run();
    else
    {
        printf("This is for CLI, please run with --daemon.\n");
        return 0;
    }
}
