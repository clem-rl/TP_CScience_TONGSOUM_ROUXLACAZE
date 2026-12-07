// THONG SOUM Julaivane
// ROUX--LACAZE Clémentine
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#include <sys/sysmacros.h> // for STDOUT_FILENO: fid of current shell

#include <sys/types.h>
#include <string.h>

#define BUFSIZE 128

int main() {
  char welcome[BUFSIZE];
  size_t nbytes;
  
  // putting the welcome message in the buffer welcome
  strcpy(welcome, "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\nenseash %");
  // getting the number of bytes that will have to be written
  nbytes= strlen(welcome);
  
  // writing and error management
  if (write(STDOUT_FILENO, welcome, nbytes) == -1){
    perror("write");
    close(STDOUT_FILENO);
    exit(EXIT_FAILURE);
  }
  // not closing the micro shell
  exit(EXIT_SUCCESS);
}
