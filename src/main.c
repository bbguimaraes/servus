#include <stdio.h>
#include <string.h>

static void usage(const char *const *argv) {
    fprintf(
        stderr,
"Usage: %s CMD\n"
"\n"
"Commands:\n"
"\n"
"    help:                  this help\n",
        *argv);
}

int main(int argc, const char *const *argv) {
    (void)argc;
    if(!argv[1] || strcmp(argv[1], "help") == 0)
        return usage(argv), 0;
    return usage(argv), 1;
}
