#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char buf[2014];
char separated[] = " -\r\t\n./,";

int
main(int argc, char *argv[])
{
    int fd, i, j, n;
    char c;
    int word;

    if (argc < 2) {
        fprintf(2, "Usage: sixfive files...");
        exit(1);
    }

    for (i = 1; i < argc; i++) {
        //printf("%d\t->\t%s\n", i-1, argv[i]);
        if ((fd = open(argv[i], O_RDONLY)) < 0) {
            fprintf(2, "sixfive: cannot open %s\n", argv[i]);
            exit(1);
        }
        j = 0;
        while ((n = read(fd, &c, 1)) == 1) {
            if (!strchr(separated, c))
                buf[j++] = c;
            else {
                buf[j] = '\0';
                word = atoi(buf);
                if ((word % 5) == 0 || (word % 6) == 0)
                    printf("%d\n", word);
                j = 0;
            }
        }
        buf[j] = '\0';
        word = atoi(buf);
        if ((word % 5) == 0 || (word % 6) == 0)
            printf("%d\n", word);

    }

    exit(0);
}