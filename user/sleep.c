#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(2, "usage: sleep <ticks>\n");
        exit(1);
    }
    char *s = argv[1];
    if (*s == '\0') {
        fprintf(2, "usage: sleep <ticks>\n");
        exit(1);
    }
    for (int i = 0; s[i]; i++) {
        if (s[i] < '0' || s[i] > '9') {
            fprintf(2, "usage: sleep <ticks>\n");
            exit(1);
        }
    }
    pause(atoi(argv[1]));
    exit(0);
}

