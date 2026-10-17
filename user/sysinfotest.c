#include "kernel/types.h"
#include "kernel/sysinfo.h"
#include "user/user.h"

int main() {
    struct sysinfo info;
    sysinfo(&info);
    printf("freemem: %ld\nnproc: %ld\nnopenfile: %ld\n",
           info.freemem, info.nproc, info.nopenfile);
    exit(0);
}
