#ifndef SERVUS_SERVER_H
#define SERVUS_SERVER_H

#include <stdbool.h>
#include <stdint.h>

#include <strata/os/const.h>

struct server {
    int socket;
    uint8_t flags;
    char socket_path[STRATA_MAX_PATH];
};

bool server_init(struct server *s);
bool server_destroy(struct server *s);
bool server_exec(struct server *s);
bool server_send(const char *cmd);

#endif
