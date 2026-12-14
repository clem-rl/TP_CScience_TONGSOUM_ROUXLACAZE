# TP_CScience_TONGSOUM_ROUXLACAZE

## Introduction
During this lab session, we are going to create a tiny shell. In this shell, we should be able to launch command and read informations about its execution.

## Session 1
To begin, we displayed the **welcome message**. We have created a function to print the welcome message followed by a **prompt enseash%** on the screen each time we start the ./enseash. 

![welcome](figures/welcome.png)

To continue, we decided to create an other file to implement the new functionality **Read-Eval-Print Loop**.
For the rest of the lab, each time we have a new function, we created an other c file, which incorporates the previous point. The enseash_repl file is related to the REPL functionality, which should execute a command and return to the enseash % prompt.

It is a `while(1)` loop of 3 steps :
- read the command entered by user 
- execute the command
- print the prompt and wait for a new command

Using the `read` function saves the user input in a buffer including the end of line symbol. However, the `execlp` function cannot have it as a parameter as is, we have to get rid of the symbol. After a few tries we seem to have managed it. Indeed, we can see in the screenshot below the error message displayed right after the cleaned up command was written. There is still an error that will have to be fixed net session.

![date](figures/cleancmd.png)

Then, we began to manage the **exit command**. Here are the different steps of the function :
- read the command wrote by the user in the shell
- check if the user wants to exit the shell
- display bye message and close the shell

As the welcome message tells us, a user has to type "exit" to quit the shell. In order to execute this command, we compare the user's command and the string "exit" with `strcmp`. If they are the same, we execute the exit_function (bye message + closing shell).

Next session, we will fix the `repl` function and test the `exit` command.

##  Session 2

We began the session by testing the `exit` function without the `repl`. As you can see below, it works well :

![exit](figures/exit.png)

While Clémentine was fixing the `repl` function, Julaïvane continued coding the other features.

Displaying the whole commclean buffer showed that, while the beginning was the command, the rest of the buffer was filled with the welcome message. To correct this, we used `malloc` to allocate a space in memory for commclean that would be exactly the length of comm -1. That worked.

Then, we tried to display the **return or signal code** next to the enseash prompt. In order to do this, we needed to concatenante strings, and to convert the integers returned by a function or a signal code to string.

We used the following functions: 
-`WEXITSTATUS(status)` and `WTERMSIG(status)` function retrieves the return code as an int.
-`snprintf` stores its last argument in a char buffer (rather than in a stream like printf) with the specified format, here decimal.

with the concatenation of the different argument, the shell will display the return code in to the prompt.

![return code](figures/returnCode.png)

In the example, we tried the command date and it succeeded [exit 0].

With the print of the return code we wanted to display the **time of commands execution**. For this feature, we needed to access to the clock before and after executing a function. In calculating the difference between this two values, we can compute the execution time.

We chose the following moments to store the values of the clock :
- right before creating the child process (the creation of the fork starts the execution of the command).
- right after the execution in the child is over.


The given function to have access to the clock is `clock_gettime`. It stores the clock value in a structure. We chose to take the time in nanoseconds and converted it to milliseconds for more relevant precision.

Furthermore, both the calls are done in the same process, the father.

To display our value of time execution, we needed to convert the difference (int) into a string. This enabled us to concatenate it to the prompt string.

![return code](figures/gettime_date.png)

As we can see on the example, the command date was executed with success in 3 ms.

## Conclusion

This lab session provided hands-on experience with core Linux system programming concepts by building a minimal shell (enseash) from scratch. We learned how to and interact with the terminal, by reading user inputs from it and displaying messages.

The main fuctions we learned to use were execlp, malloc, memcpy, strcpy and strcat, as well as snprintf.
