#ifndef UPROC_H
#define UPROC_H

struct uproc {
    int pid;
    int ppid;
    int state;
    unsigned long sz;
    char name[16];
};

#endif
