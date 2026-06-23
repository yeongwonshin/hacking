#include <stdio.h>
#include <unistd.h>

char gbuf[32];

/* Your goal is to execute this function with "secret.txt" as argument. */
void run_cat(char *filepath) {
  char *argv[3];
  argv[0] = "/bin/cat";
  argv[1] = filepath;
  argv[2] = NULL;
  execv(argv[0], argv);
}

void safe(void) {
  printf("Input your message in global buffer: ");
  read(0, gbuf, sizeof(gbuf));
}

void vuln(void) {
  char buf[20];
  printf("Input your message in stack buffer: ");
  read(0, buf, 64);
}

int main(void) {
  setvbuf(stdin, NULL, _IONBF, 0);
  setvbuf(stdout, NULL, _IONBF, 0);
  safe();
  vuln();
  return 0;
}
