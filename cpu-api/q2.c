#include <fcntl.h>     // file control ops
#include <stdio.h>     // I/O
#include <stdlib.h>    // standard library
#include <string.h>    // string utilities
#include <sys/stat.h>  // file characteristics/stats
#include <sys/wait.h>  // wait for process termination
#include <unistd.h>    // symbolic constants

/*
Write a program that opens a file (with the open() system call)
and then calls fork() to create a new process. Can both the child
and parent access the file descriptor returned by open()? What
happens when they are writing to the file concurrently, i.e., at the
same time?
*/
int main(int argc, char const* argv[]) {
  int fd = open("./q2.output", O_CREAT | O_RDWR, S_IRWXU);
  int rc = fork();

  if (rc < 0) {
    fprintf(stderr, "fork failed\n");
    exit(1);
  } else if (rc == 0) {
    // child process
    printf("fd = %d (oid: %d, child)\n", fd, getpid());
    write(fd, "abcd\n", strlen("abcd\n"));
  } else {
    // parent process
    int rc_wait = wait(NULL);  // wait for child to finish
    printf("fd = %d (pid: %d, parent)\n", fd, getpid());
    write(fd, "efgh\n", strlen("efgh\n"));
  }

  return 0;
}