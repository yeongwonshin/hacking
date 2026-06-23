#include <stdio.h>
#include <string.h>
#include <unistd.h>

char secret[16];

int main(void) {
  char buf[36];
  volatile int invalid;
  FILE *fp;

  fp = fopen("secret.txt", "r");
  fgets(secret, sizeof(secret), fp);
  fclose(fp);

  read(0, buf, sizeof(buf));
  invalid = strchr(buf, '$') != NULL;
  if (invalid) {
    printf("'$' is not allowed\n");
  } else {
    printf(buf);
  }

  return 0;
}
