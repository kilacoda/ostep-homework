#include <fcntl.h>     // file control ops
#include <stdio.h>     // I/O
#include <stdlib.h>    // standard library
#include <string.h>    // string utilities
#include <sys/stat.h>  // file characteristics/stats
#include <sys/wait.h>  // wait for process termination
#include <unistd.h>    // symbolic constants

/*

*/
int main(int argc, char const* argv[]) {
  int rc = fork();

  if (rc < 0) {
    fprintf(stderr, "fork failed\n");
    exit(1);
  } else if (rc == 0) {
    // child process
    close(STDOUT_FILENO);
    printf("hi me iz child");  // nothing happens? I guess it's written to
                               // /dev/tty but since stdout is closed, we never
                               // actually retrieve it from there.
  } else {
    // parent process
    int rc_wait = wait(NULL);  // wait for child to finish
  }

  return 0;
}