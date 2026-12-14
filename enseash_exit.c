
// THONG SOUM Julaivane
// ROUX--LACAZE Clémentine
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#include <sys/sysmacros.h> // for STDOUT_FILENO: fid of current shell

#include <sys/types.h>
#include <string.h>

#include <sys/wait.h>

#define BUFSIZE 128

int prompt(){
  char pr[BUFSIZE];
  size_t nbytes;
  
  // putting the prompt in the buffer pr
  strcpy(pr, "enseash % ");
  // getting the number of bytes that will have to be written
  nbytes= strlen(pr);
  
  // writing and error management
  if (write(STDOUT_FILENO, pr, nbytes) == -1){
    perror("write");
    close(STDOUT_FILENO);
    exit(EXIT_FAILURE);
  }
  // not closing the micro shell
  return EXIT_SUCCESS;
}

int welcome_msg() {
  char welcome[BUFSIZE];
  size_t nbytes;
  
  // putting the welcome message in the buffer welcome
  strcpy(welcome, "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n");
  // getting the number of bytes that will have to be written
  nbytes= strlen(welcome);
  
  // writing welcome message, error management
  if (write(STDOUT_FILENO, welcome, nbytes) == -1){
    perror("write");
    close(STDOUT_FILENO);
    exit(EXIT_FAILURE);
  }
  
  // printing prompt
  if (prompt() == -1){
    exit(EXIT_FAILURE);
  }
  
  // not closing the micro shell
  return EXIT_SUCCESS;
}

int repl(){
  ssize_t ret;
  char comm[BUFSIZE];
  char commclean[BUFSIZE];
  
  int pid;
  int status;
  
  while (1) {
    // reading user input into the buffer comm
    ret = read(STDIN_FILENO, comm, BUFSIZE);
    if (ret == -1) {
      // error management for read
      perror("read");
      close(STDIN_FILENO);
      exit(EXIT_FAILURE);
    }
    // getting rid of the end of line symbol at the end of the comm string
    memcpy(commclean, comm, ret-1); //copies ret-1 bytes of comm in commclean
    // checking modif
    if (write(STDOUT_FILENO, commclean, ret-1) == -1){
      perror("write");
      close(STDOUT_FILENO);
      exit(EXIT_FAILURE);
    }
  
    // executing user command
    // creating a child for exec because it replaces the code after its call
    pid= fork();
    
    if (pid != 0){ // father
      wait(&status); // wait for execution of the command by child
    }
    else { // child
      // executing command with execXY: comm as file name corresponding to the command (Y=p), and no arguments ( X=l, args ending with (char *)NULL )
      execlp(commclean, commclean, (char *)NULL);
      // if the execlp worked, the following code should have been replaced
      perror("execlp");
      exit(EXIT_FAILURE);
    }
    
    // printing prompt
    if (prompt() == -1){
      exit(EXIT_FAILURE);
    }
  } 
  
  return EXIT_SUCCESS;
}

int print_exit() {
  char bye[BUFSIZE];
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

int exit_function(){
    char command[BUFSIZE];
    size_t nbyte = BUFSIZE;
    ssize_t bytes_read;
    
    bytes_read = read(STDIN_FILENO, command, nbyte); //return the number of bytes read from the standard input
    if (bytes_read == -1){
        perror("read");
        exit(EXIT_FAILURE);
   }
   
   // if the command is "exit", call the exit_function
   if (strncmp(command, "exit", 4) == 0) {
    print_exit();
   }
   
   exit(EXIT_SUCCESS);
}

int main(){
  if (welcome_msg() == -1){
    exit(EXIT_FAILURE);
  }
  
  
  if (exit_function() == -1){
    exit(EXIT_FAILURE);
  }

  

  exit(EXIT_SUCCESS);
}