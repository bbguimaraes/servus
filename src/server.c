#include "server.h"

#include <assert.h>
#include <string.h>

#include <strata/lua.h>
#include <strata/os/const.h>
#include <strata/os/io.h>
#include <strata/os/path.h>
#include <strata/os/socket.h>
#include <strata/util.h>

#include "lua.h"

#define SOCKET_PATH "socket"
#define BUFFER_SIZE 4096

static_assert(STRATA_SIGNALFD_MSG_SIZE <= BUFFER_SIZE);

enum flags {
    EXIT = 1u << 0,
};

static bool process_socket(struct server *s, char buffer[static BUFFER_SIZE]) {
    const int fd = socket_accept(s->socket_path, s->socket);
    if(fd == -1)
        return false;
    bool ret = false;
    size_t n = BUFFER_SIZE - 1;
    if(!file_read(fd, buffer, &n))
        goto end;
    buffer[n] = 0;
    (void)lua_exec_str(s->L, buffer);
    ret = true;
end:
    ret = file_close(fd) && ret;
    return ret;
}

bool server_init(struct server *s) {
    char *const dst = os_conf_dir(s->conf_path, NULL);
    if(!dst)
        return false;
    if(!path_join(
        s->conf_path, (size_t)(dst - s->conf_path),
        "", "servus", "init.lua", NULL
    ))
        return false;
    if(!path_join(s->socket_path, 0, SOCKET_PATH, NULL))
        return false;
    lua_State *const L = s->L = lua_create();
    if(!L)
        goto err;
    if(!lua_exec_file(L, s->conf_path))
        goto err;
    const int backlog = 8;
    const int socket = s->socket = socket_create_unix(s->socket_path, backlog);
    if(socket == -1)
        goto err;
    return true;
err:
    lua_destroy(L);
    return false;
}

bool server_destroy(struct server *s) {
    bool ret = true;
    ret = socket_destroy(s->socket_path, s->socket) && ret;
    lua_destroy(s->L);
    return ret;
}

bool server_exec(struct server *s) {
    struct strata_signal_mask sig_mask;
    const int sig = signal_fd(-1, &sig_mask, STRATA_SIGINT, 0);
    if(sig == -1)
        return false;
    char buffer[BUFFER_SIZE];
    while(!(s->flags & EXIT)) {
        enum { SIGNAL, SOCKET };
        const int fds[] = {[SIGNAL] = sig, [SOCKET] = s->socket};
        const int *fd = file_poll(ARRAY_SIZE(fds), fds);
        switch(fd - fds) {
        case SIGNAL:
            if(!file_read_all(sig, buffer, STRATA_SIGNALFD_MSG_SIZE))
                goto end;
            s->flags |= EXIT;
            break;
        case SOCKET:
            if(!process_socket(s, buffer))
                goto end;
            break;
        }
    }
end:
    bool ret = s->flags & EXIT;
    ret = signal_restore_mask(&sig_mask) && ret;
    ret = file_close(sig) && ret;
    return ret;
}

bool server_send(const char *cmd) {
    char path[STRATA_MAX_PATH];
    if(!path_join(path, 0, SOCKET_PATH, NULL))
        return false;
    const int socket = socket_connect(path);
    if(socket == -1)
        return false;
    bool ret = true;
    ret = file_write_all(socket, cmd, strlen(cmd)) && ret;
    ret = file_close(socket) && ret;
    return ret;
}
