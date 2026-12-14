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

We began to test the `exit` function without the `repl`. As you can see below, it works well :

![exit](figures/exit.png)

While Clémentine tried to fix the `repl` function, Julaïvane continued to coding the other features.

