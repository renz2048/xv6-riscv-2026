#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int tick;

  if (argc < 2) {
    fprintf(2, "Usage: sleep time");
    exit(1);
  }

  tick = atoi(argv[1]);

  pause(tick);

  exit(0);
}