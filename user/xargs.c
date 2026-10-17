#include "kernel/types.h"
#include "user/user.h"

#define MAXARGS 16
#define MAXBUF  256

static char basebuf[MAXARGS][MAXBUF];
static char tokbuf[MAXARGS][MAXBUF];
static char *cmd[MAXARGS];
static char *run[MAXARGS];

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(2, "usage: xargs <cmd> [args]\n");
        exit(1);
    }

    int n_flag = 0, n_val = 0, base = 1;
    if (argc >= 4 && strcmp(argv[1], "-n") == 0) {
        n_flag = 1;
        n_val  = atoi(argv[2]);
        base   = 3;
    }

    int nb = 0;
    for (int i = base; i < argc && nb < MAXARGS - 1; i++) {
        memmove(basebuf[nb], argv[i], strlen(argv[i]) + 1);
        cmd[nb] = basebuf[nb];
        nb++;
    }

    char linebuf[MAXBUF];
    int  pos = 0;
    char ch;
    int  got;

    while (1) {
        pos = 0;
        got = 0;
        while (read(0, &ch, 1) == 1) {
            got = 1;
            if (ch == '\n') break;
            if (pos < MAXBUF - 1) linebuf[pos++] = ch;
        }
        if (!got) break;
        linebuf[pos] = '\0';

        char *toks[MAXARGS];
        int nt = 0, i = 0;
        while (linebuf[i] != '\0' && nt < MAXARGS - 1) {
            while (linebuf[i] == ' ' || linebuf[i] == '\t') i++;
            if (linebuf[i] == '\0') break;
            int s = i;
            while (linebuf[i] != '\0' && linebuf[i] != ' ' && linebuf[i] != '\t') i++;
            int len = i - s;
            memmove(tokbuf[nt], linebuf + s, len);
            tokbuf[nt][len] = '\0';
            toks[nt] = tokbuf[nt];
            nt++;
        }
        if (nt == 0) continue;

        if (!n_flag) {
            for (int j = 0; j < nb; j++) run[j] = cmd[j];
            for (int j = 0; j < nt; j++) run[nb + j] = toks[j];
            run[nb + nt] = 0;
            int pid = fork();
            if (pid == 0) { exec(run[0], run); exit(1); }
            wait(0);
        } else {
            int wi = 0;
            while (wi < nt) {
                for (int j = 0; j < nb; j++) run[j] = cmd[j];
                int batch = 0;
                while (wi < nt && batch < n_val) {
                    run[nb + batch] = toks[wi];
                    wi++; batch++;
                }
                run[nb + batch] = 0;
                int pid = fork();
                if (pid == 0) { exec(run[0], run); exit(1); }
                wait(0);
            }
        }
    }

    exit(0);
}
