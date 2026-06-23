#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CMD_FORMAT "ls -l ./%s"

// This function executes the provided command line string, 'cmd'. You don't
// need to know the internals of this function.
void my_system(char *cmd);

void read_line(char *buf, int bufsize) {
  if (!fgets(buf, bufsize, stdin)) {
    exit(1);
  }
  buf[strcspn(buf, "\n")] = '\0';// Replace the trailing newline character.
} 

int main(void) {
  char cmd_buf[64];
  char input_buf[32];

  setvbuf(stdin, NULL, _IONBF, 0);

  puts("Welcome to file/directory listing service");
  puts("Input the file you want to list");
  puts("(Just press enter to list the current directory)");
  read_line(input_buf, sizeof(input_buf));
  if (strchr(input_buf, ';') != NULL) {
    puts("You cannot use semicolon (;) in the input!");
    exit(1);
  }

  snprintf(cmd_buf, sizeof(cmd_buf), CMD_FORMAT, input_buf);
  my_system(cmd_buf);
  puts("Failed to execute 'ls' program!");
  exit(1);
}
