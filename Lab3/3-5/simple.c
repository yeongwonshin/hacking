#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

char msg[] = "Sometimes simpler program is harder to exploit ^_^\n";

int main(void) {
  char buf[16];
  write(1, msg, strlen(msg));
  read(0, buf, 80);
  return 0;
}
