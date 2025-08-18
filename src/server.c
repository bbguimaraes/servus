#include "server.h"

#include <assert.h>

#include <strata/os/const.h>
#include <strata/os/io.h>
#include <strata/os/path.h>
#include <strata/os/socket.h>
#include <strata/util.h>

#define SOCKET_PATH "socket"
#define BUFFER_SIZE 4096

static_assert(STRATA_SIGNALFD_MSG_SIZE <= BUFFER_SIZE);

static bool process_socket(struct server *s, char buffer[static BUFFER_SIZE]) {
    const int fd = socket_accept(s->socket_path, s->socket);
    if(fd == -1)
        return false;
    bool ret = false;
    size_t n = BUFFER_SIZE - 1;
    if(!file_read(fd, buffer, &n))
        goto end;
    buffer[n] = 0;
    ret = true;
end:
    ret = file_close(fd) && ret;
    return ret;
}

bool server_init(struct server *s) {
    if(!path_join(s->socket_path, 0, SOCKET_PATH, NULL))
        return false;
    const int backlog = 8;
    const int socket = s->socket = socket_create_unix(s->socket_path, backlog);
    if(socket == -1)
        return false;
    return true;
}

bool server_destroy(struct server *s) {
    bool ret = true;
    ret = socket_destroy(s->socket_path, s->socket) && ret;
    return ret;
}

bool server_exec(struct server *s) {
    struct strata_signal_mask sig_mask;
    const int sig = signal_fd(-1, &sig_mask, STRATA_SIGINT, 0);
    if(sig == -1)
        return false;
    bool ret = false;
    char buffer[BUFFER_SIZE];
    for(;;) {
        enum { SIGNAL, SOCKET };
        const int fds[] = {[SIGNAL] = sig, [SOCKET] = s->socket};
        const int *fd = file_poll(ARRAY_SIZE(fds), fds);
        switch(fd - fds) {
        case SIGNAL:
            if(!file_read_all(sig, buffer, STRATA_SIGNALFD_MSG_SIZE))
                goto err;
            ret = true;
            goto end;
        case SOCKET:
            if(!process_socket(s, buffer))
                goto err;
            break;
        }
    }
end:
    ret = true;
err:
    ret = signal_restore_mask(&sig_mask) && ret;
    ret = file_close(sig) && ret;
    return ret;
}
