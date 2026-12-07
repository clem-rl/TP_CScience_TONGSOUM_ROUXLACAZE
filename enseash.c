#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#include <sys/sysmacros.h> // for STDOUT_FILENO: fid of current shell

#include <sys/types.h>
#include <string.h>

#define BUFSIZE 128

int main() {
  char buf[BUFSIZE];
  size_t nbytes;
  
  // putting the welcome message in the buffer buf
  strcpy(buf, "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\nenseash %\n");
  // getting the number of bytes that will have to be written
  nbytes= strlen(buf);
  
  // writing and error management
  if (write(STDOUT_FILENO, buf, nbytes) == -1){
    perror("write");
    close(STDOUT_FILENO);
    exit(EXIT_FAILURE);
  }
  close(STDOUT_FILENO);
  exit(EXIT_SUCCESS);
}
