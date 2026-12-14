// THONG SOUM Julaivane
// ROUX--LACAZE Clémentine
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#include <sys/sysmacros.h> // for STDOUT_FILENO: fid of current shell

#include <sys/types.h>
#include <string.h>

#include <sys/wait.h>

#include <time.h>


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
  
  return EXIT_SUCCESS;
}

int repl(){
  ssize_t ret;
  char comm[BUFSIZE];
  char *commclean;
  
  int pid;
  int status;
 
  // buffers for our new prompt and status
  char promptbuf[BUFSIZE];
  char status_c[BUFSIZE];
  size_t nbytes;

  // manage execution time of the command
  struct timespec begin, end;

  long long duration;
  char timebuf[BUFSIZE];

  while (1) {
    // reading user input into the buffer comm
    ret = read(STDIN_FILENO, comm, BUFSIZE);
    if (ret == -1) {
      // error management for read
      perror("read");
      close(STDIN_FILENO);
      exit(EXIT_FAILURE);
    }
    
    // checking if the user wants to exit the shell
    if (strncmp(comm, "exit", 4) == 0) {
      print_exit();
      // closing the tiny shell
      close(STDOUT_FILENO);
      exit(EXIT_SUCCESS);
    }
    
    // getting rid of the end of line symbol at the end of the comm string
    // 'cleaned-up' string will be in buffer commclean
      // appropriate size for buffer commclean is ret-1, we allocate it the exact size needed in the memory
    commclean= malloc(ret-1);
    if (commclean == NULL){ // error management
      perror("malloc");
      close(STDOUT_FILENO);
      exit(EXIT_FAILURE);
    }
    // copying the ret-1 bytes of comm in commclean
    memcpy(commclean, comm, ret-1);
  
    // executing user command
        //getting time before and after the execution of the command 
    if (clock_gettime(CLOCK_REALTIME, &begin) == -1) {
        perror("clock_gettime");
        close(STDOUT_FILENO);
        exit(EXIT_FAILURE);
    }
    // creating a child for exec because it replaces the code after its call
    pid= fork();
    
    if (pid != 0){ // father
      wait(&status); // wait for execution of the command by child

      if (clock_gettime(CLOCK_REALTIME, &end) == -1) {
        perror("clock_gettime");
        close(STDOUT_FILENO);
        exit(EXIT_FAILURE);
      }

      strcpy(promptbuf, "enseash ");
      
      // concatenating the exit status of the command to the prompt
      if (WIFEXITED(status)) {
          strcat(promptbuf, "[exit:");
          snprintf(status_c , sizeof(status_c), "%d", WEXITSTATUS(status)); // convert int to string
          strcat(promptbuf, status_c);

      }
      else if (WIFSIGNALED(status)) {
          strcat(promptbuf, "[signal:");
          snprintf(status_c, sizeof(status_c), "%d", WTERMSIG(status));
          strcat(promptbuf, status_c);

      }


      //time of the execution
      duration = (end.tv_nsec/1000000) - (begin.tv_nsec/1000000); //converting to milliseconds
      snprintf(timebuf, sizeof(timebuf), "%lld", duration);

      strcat(promptbuf, "|");
      strcat(promptbuf, timebuf);
      strcat(promptbuf, "ms] %");
      nbytes= strlen(promptbuf);

      if (write(STDOUT_FILENO, promptbuf, nbytes) == -1){
        perror("write");
        close(STDOUT_FILENO);
        exit(EXIT_FAILURE);
      }
    }
    else { // child
   
     
      execlp(commclean, commclean, (char *)NULL);

      // if the execlp worked, the following code should have been replaced
      perror("execlp");
      exit(EXIT_FAILURE);
    }
    
    }
  return EXIT_SUCCESS;
}

int main(){
  if (welcome_msg() == -1){
    exit(EXIT_FAILURE);
  }
  
  if (repl() == -1){
    exit(EXIT_FAILURE);
  }  


  exit(EXIT_SUCCESS);
}
