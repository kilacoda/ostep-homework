#include <fcntl.h>     // file control ops
#include <stdio.h>     // I/O
#include <stdlib.h>    // standard library
#include <string.h>    // string utilities
#include <sys/stat.h>  // file characteristics/stats
#include <sys/wait.h>  // wait for process termination
#include <unistd.h>    // symbolic constants

/*
Write a program that calls fork(). Before calling fork(), have the
main process access a variable (e.g., x) and set its value to something (e.g.,
100). What value is the variable in the child process? What happens to the
variable when both the child and parent change the value of x?
*/
int main(int argc, char const* argv[]) {
  int x = 1000;
  int rc = fork();

  if (rc < 0) {
    fprintf(stderr, "fork failed\n");
    exit(1);
  } else if (rc == 0) {
    // child process
    x = 123;
    printf("value of x in child (pid: %d): %d\n", getpid(), x);
  } else {
    // parent process
    x = 321;
    printf("value of x in parent (pid: %d): %d\n", getpid(), x);
  }

  return 0;
}
