#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#include <sys/sysmacros.h>

#include <sys/types.h>
#include <string.h>

#define BUFFSIZE 128

int exit_function() {
  char bye[BUFFSIZE];
  size_t nbytes;
  
  // putting the bye message in the buffer bye
  strcpy(bye, "bye, bye ...\n");
  // getting the number of bytes that will have to be written
  nbytes= strlen(bye);
  
  // writing and error management
  if (write(STDOUT_FILENO, bye, nbytes) == -1){
    perror("write");
    close(STDOUT_FILENO);
    exit(EXIT_FAILURE);
  }
  
  // closing the tiny shell
  close(STDOUT_FILENO);
  exit(EXIT_SUCCESS);
}

int main(){
    char command[BUFFSIZE];
    size_t nbyte = BUFFSIZE;
    ssize_t bytes_read;
    
    bytes_read = read(STDIN_FILENO, command, nbyte); //return the number of bytes read from the standard input
    if (bytes_read == -1){
        perror("read");
        exit(EXIT_FAILURE);
   }
   
   // if the command is "exit", call the exit_function
   if (strcmp(command, "exit") == 0) {
    exit_function();
   }
   
   exit(EXIT_SUCCESS);
}
