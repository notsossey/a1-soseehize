#include "kernel/types.h"
#include "kernel/uproc.h"
#include "user/user.h"

#define NPROC 64

static char *states[] = {
    "UNUSED  ",
    "USED    ",
    "SLEEPING",
    "RUNNABLE",
    "RUNNING ",
    "ZOMBIE  "
};

int main() {
    struct uproc up[NPROC];
    int n = getprocs(up, NPROC);
    if(n < 0) {
        fprintf(2, "ps: getprocs failed\n");
        exit(1);
    }
    printf("PID\tPPID\tSTATE\t\tSIZE\tNAME\n");
    for(int i = 0; i < n; i++) {
        char *state = (up[i].state >= 0 && up[i].state < 6)
                      ? states[up[i].state] : "???";
        printf("%d\t%d\t%s\t%ld\t%s\n",
               up[i].pid, up[i].ppid, state, up[i].sz, up[i].name);
    }
    exit(0);
}
