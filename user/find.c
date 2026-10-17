#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "user/user.h"

int match(char *p, char *s) {
    if (*p == '\0') return *s == '\0';
    if (*p == '*') {
        do {
            if (match(p + 1, s)) return 1;
        } while (*s++);
        return 0;
    }
    return (*p == *s) && match(p + 1, s + 1);
}

void find(char *dir, char *pattern, int type_filter) {
    char buf[512];
    int fd;
    struct dirent de;
    struct stat st;

    if ((fd = open(dir, 0)) < 0) {
        fprintf(2, "find: cannot open %s\n", dir);
        exit(1);
    }

    while (read(fd, &de, sizeof(de)) == sizeof(de)) {
        if (de.inum == 0) continue;
        if (strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0) continue;

        int dlen = strlen(dir);
        memmove(buf, dir, dlen);
        buf[dlen] = '/';
        memmove(buf + dlen + 1, de.name, strlen(de.name) + 1);

        if (stat(buf, &st) < 0) continue;

        if (match(pattern, de.name)) {
            if (type_filter == 0 ||
                (type_filter == 1 && (st.type == T_FILE || st.type == T_DEVICE)) ||
                (type_filter == 2 && st.type == T_DIR)) {
                printf("%s\n", buf);
            }
        }

        if (st.type == T_DIR) {
            find(buf, pattern, type_filter);
        }
    }
    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(2, "usage: find <dir> <pattern> [-type f|d]\n");
        exit(1);
    }

    char *dir = argv[1];
    char *pattern = argv[2];
    int type_filter = 0;

    if (argc == 5 && strcmp(argv[3], "-type") == 0) {
        if (strcmp(argv[4], "f") == 0) type_filter = 1;
        else if (strcmp(argv[4], "d") == 0) type_filter = 2;
        else {
            fprintf(2, "find: -type must be f or d\n");
            exit(1);
        }
    }

    find(dir, pattern, type_filter);
    exit(0);
}
