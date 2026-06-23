#include <stdio.h>

/* This function will print a secret string to you. Your goal is to execute this
 * function by exploiting buffer overflow vulnerability.
 */
void print_secret(void);

void echo(void) {
  char buf2[40];
  char buf1[40];

  puts("Input your first message:");
  fgets(buf1, sizeof(buf1), stdin);
  printf("%s", buf1);

  puts("Input your second message:");
  scanf("%s", buf2);
  puts(buf2);
}

int main(void) {
  echo();
  return 0;
}
