CC = gcc
CFLAGS = -Wall -Wextra -O2 -Isrc -Ithird_party
LDFLAGS = -lpthread

SRC = src/main.c src/daemon.c src/ipc.c src/scheduler.c src/jobs.c \
      src/db.c src/platform.c src/config.c third_party/sqlite3.c

all: scheduler

scheduler: $(SRC)
    $(CC) $(CFLAGS) -o scheduler $(SRC) $(LDFLAGS)

clean:
    rm -f scheduler