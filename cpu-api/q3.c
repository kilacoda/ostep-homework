#include <fcntl.h>     // file control ops
#include <stdio.h>     // I/O
#include <stdlib.h>    // standard library
#include <string.h>    // string utilities
#include <sys/stat.h>  // file characteristics/stats
#include <sys/wait.h>  // wait for process termination
#include <unistd.h>    // symbolic constants

/*
Write another program using fork(). The child process should
print “hello”; the parent process should print “goodbye”. You should
try to ensure that the child process always prints first; can you do
this without calling wait() in the parent?
*/
int main(int argc, char const* argv[]) {
  int rc = fork();

  if (rc < 0) {
    fprintf(stderr, "fork failed\n");
    exit(1);
  } else if (rc == 0) {
    // child process
    printf("hello\n");
  } else {
    // parent process
    // int rc_wait = wait(NULL);  // wait for child to finish
    sleep(1);  // hack to do it without wait()
    printf("goodbye\n");
  }

  return 0;
}