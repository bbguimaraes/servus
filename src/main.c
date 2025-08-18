#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "server.h"

static void usage(const char *const *argv) {
    fprintf(
        stderr,
"Usage: %s CMD\n"
"\n"
"Commands:\n"
"\n"
"    help:                  this help\n"
"    server:                process requests\n",
        *argv);
}

static bool cmd_server(void) {
    struct server server = {
        .socket = -1,
    };
    if(!server_init(&server))
        return false;
    bool ret = true;
    ret = server_exec(&server) && ret;
    ret = server_destroy(&server) && ret;
    return ret;
}

int main(int argc, const char *const *argv) {
    (void)argc;
    if(!argv[1] || strcmp(argv[1], "help") == 0)
        return usage(argv), 0;
    if(strcmp(argv[1], "server") == 0)
        return !cmd_server();
    return usage(argv), 1;
}
