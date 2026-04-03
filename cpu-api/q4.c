#include <fcntl.h>     // file control ops
#include <stdio.h>     // I/O
#include <stdlib.h>    // standard library
#include <string.h>    // string utilities
#include <sys/stat.h>  // file characteristics/stats
#include <sys/wait.h>  // wait for process termination
#include <unistd.h>    // symbolic constants

/*
Write a program that calls fork() and then calls some form of
exec() to run the program /bin/ls. See if you can try all of the
variants of exec(), including (on Linux) execl(), execle(),
execlp(), execv(), execvp(), and execvpe(). Why do
you think there are so many variants of the same basic call?

*/
int main(int argc, char const* argv[]) {
  int rc = fork();

  
  if (rc < 0) {
    fprintf(stderr, "fork failed\n");
    exit(1);
  } else if (rc == 0) {
    // child process
    char *myargs[3];
    myargs[0] = strdup("/bin/ls");
    myargs[1] = strdup(".");
    myargs[2] = NULL;
  
    execvp(myargs[0], myargs);
    
  } else {
    // parent process
    int rc_wait = wait(NULL);  // wait for child to finish
    char *myargs[3];
    myargs[0] = strdup("/bin/ls");
    myargs[1] = strdup(".");
    myargs[2] = NULL;
  
    execvp(myargs[0], myargs);
  }

  return 0;
}