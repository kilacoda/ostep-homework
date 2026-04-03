#include <fcntl.h>     // file control ops
#include <stdio.h>     // I/O
#include <stdlib.h>    // standard library
#include <string.h>    // string utilities
#include <sys/stat.h>  // file characteristics/stats
#include <sys/wait.h>  // wait for process termination
#include <unistd.h>    // symbolic constants

/*
Write a slight modification of the previous program, this time using waitpid()
instead of wait(). When would waitpid() be useful?

*/
int main(int argc, char const* argv[]) {
  int rc = fork();

  if (rc < 0) {
    fprintf(stderr, "fork failed\n");
    exit(1);
  } else if (rc == 0) {
    // child process
    // int rc_wait = wait(NULL);  // wait for child to finish
    // printf("rc_wait: %d(pid: %d, parent)", rc_wait,
    //    getpid());  // doesn't do anything! nothing to wait for!
    printf("hi me iz child\n");
  } else {
    // parent process
    int rc_wait = waitpid(getpid(), NULL, WNOHANG);  // wait for child to finish
    printf("rc_wait: %d (pid: %d, parent)\n", rc_wait, getpid());
    printf("Hello there. I am a parent.\n");
  }

  return 0;
}