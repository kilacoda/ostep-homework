#include <fcntl.h>     // file control ops
#include <stdio.h>     // I/O
#include <stdlib.h>    // standard library
#include <string.h>    // string utilities
#include <sys/stat.h>  // file characteristics/stats
#include <sys/wait.h>  // wait for process termination
#include <unistd.h>    // symbolic constants

/*
Now write a program that uses wait() to wait for the child process
to finish in the parent. What does wait() return? What happens if
you use wait() in the child?
*/
int main(int argc, char const* argv[]) {
  int rc = fork();

  if (rc < 0) {
    fprintf(stderr, "fork failed\n");
    exit(1);
  } else if (rc == 0) {
    // child process
    int rc_wait = wait(NULL);  // wait for child to finish
    printf("rc_wait: %d(pid: %d, parent)", rc_wait,
           getpid());  // doesn't do anything! nothing to wait for!
    printf("hi me iz child\n");
  } else {
    // parent process
    // int rc_wait = wait(NULL);  // wait for child to finish
    // printf("rc_wait: %d (pid: %d, parent)\n", rc_wait, getpid());
    printf("Hello there. I am a parent.\n");
  }

  return 0;
}