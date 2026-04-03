#include <fcntl.h>     // file control ops
#include <stdio.h>     // I/O
#include <stdlib.h>    // standard library
#include <string.h>    // string utilities
#include <sys/stat.h>  // file characteristics/stats
#include <sys/wait.h>  // wait for process termination
#include <unistd.h>    // symbolic constants

int TEST_BUFFER_SIZE = 128;

/*
Write a program that creates two children, and connects the standard output of
one to the standard input of the other, using the pipe() system call.
*/
int main(int argc, char const* argv[]) {
  int fd[2];
  pipe(fd);

  int rc1 = fork();

  if (rc1 < 0) {
    fprintf(stderr, "fork failed\n");
    exit(1);

  } else if (rc1 == 0) {
    // child process 1

    // This took a while, but I think I understand it now. The *parent* has made
    // the pipe, which sets up read/write "ports" (file descriptors). Those are
    // copied over to each child, and we then have to manipulate them in such a
    // way:
    // -> close the file at f[0] (don't need it, child 1 does writing only, no
    // reading)
    // -> make sure stdout points to the *pipe's* write file, whatever was going
    // through stdout now goes to the pipe.
    // ->since for the second child, the stuff in fd[1] is what was sent to
    // stdout earlier, we can read it from the other end of the pipe. we then
    // make sure stdin is readsing *from the pipe*, and then can read from stdin
    // itself, completing the rerouting.

    close(fd[0]);
    dup2(fd[1], STDOUT_FILENO);
    close(fd[1]);

    printf(
        "Hi, I'm the older child. Excuse my younger sibling and their antics. "
        "(pid: %d)\n",
        getpid());

  } else {
    // parent process
    int rc2 = fork();

    if (rc2 < 0) {
      fprintf(stderr, "fork failed\n");
      exit(1);

    } else if (rc2 == 0) {
      // child process 2
      close(fd[1]);
      dup2(fd[0], STDIN_FILENO);
      close(fd[0]);

      char buf[TEST_BUFFER_SIZE];
      read(STDIN_FILENO, buf, TEST_BUFFER_SIZE);

      printf("hi me iz yungr childe (pid: %d)\n %s", getpid(), buf);
    } else {
      // parent process
      int rc_wait = wait(NULL);  // wait for child to finish
    }
    int rc_wait = wait(NULL);  // wait for child to finish
  }

  return 0;
}