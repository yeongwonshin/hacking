#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

char msg[] = "Welcome to substring extraction service!";

char gbuf[128];

int main(void) {
  char buf[64];
  int n, i1, i2;

  setvbuf(stdin, NULL, _IONBF, 0);
  setvbuf(stdout, NULL, _IONBF, 0);

  puts(msg);

  while (1) {
    memset(gbuf, 0, sizeof(gbuf));
    memset(buf, 0, sizeof(buf));
    printf("[*] Input a string that you want to slice: ");
    read(0, gbuf, 128);
    printf("[*] Input the start and end indexes to extract with: ");
    read(0, buf, 128);

    n = sscanf(buf, "%d %d", &i1, &i2);
    if (n != 2) {
      break;
    }

    if (i1 > i2) {
      printf("[*] Input indexes are invalid");
    } else { // Print out the extracted substring
      printf("[*] Here is your extracted substring: ");
      write(1, gbuf + i1, (i2 - i1));
    }
    puts("\n--------------------");
  }

  return 0;
}
