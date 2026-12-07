#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#include <sys/sysmacros.h> // for STDOUT_FILENO

#include <sys/types.h>
#include <string.h>

#define BUFSIZE 128

int main() {
  char buf[BUFSIZE];
  size_t nbytes;
  
  strcpy(buf, "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\nenseash %\n");
  nbytes= strlen(buf);
  
  if (write(STDOUT_FILENO, buf, nbytes) == -1){
    perror("write");
    close(STDOUT_FILENO);
    exit(EXIT_FAILURE);
  }
  close(STDOUT_FILENO);
  exit(EXIT_SUCCESS);
}
