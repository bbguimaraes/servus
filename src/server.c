#include "server.h"

#include <strata/os/const.h>
#include <strata/os/io.h>
#include <strata/util.h>

bool server_init(struct server *s) {
    (void)s;
    return true;
}

bool server_destroy(struct server *s) {
    (void)s;
    return true;
}

bool server_exec(struct server *s) {
    (void)s;
    struct strata_signal_mask sig_mask;
    const int sig = signal_fd(-1, &sig_mask, STRATA_SIGINT, 0);
    if(sig == -1)
        return false;
    bool ret = false;
    char buffer[STRATA_SIGNALFD_MSG_SIZE];
    for(;;) {
        enum { SIGNAL };
        const int fds[] = {[SIGNAL] = sig};
        const int *fd = file_poll(ARRAY_SIZE(fds), fds);
        switch(fd - fds) {
        case SIGNAL:
            if(!file_read_all(sig, buffer, sizeof(buffer)))
                goto err;
            ret = true;
            goto end;
        }
    }
end:
    ret = true;
err:
    ret = signal_restore_mask(&sig_mask) && ret;
    ret = file_close(sig) && ret;
    return ret;
}
