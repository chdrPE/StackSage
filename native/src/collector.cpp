#define _POSIX_C_SOURCE 200809L
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <stdio.h>
//ss_collect run [arg of program]
int main(int argc, char** argv){
    if (argc >= 3){
        if (strcmp(argv[1], "run") == 0)        //if the first argument is "run"
        {
            int pid = fork();                    //fork a new process
            if (pid == 0)
            {
                execvp(argv[2], &argv[2]);        //execute the program with the remaining arguments
                perror("execvp");
                write(STDOUT_FILENO, "Failed to execute program\n", 27);
                _exit(127);
            }
            else if (pid == -1)
            {
                write(STDOUT_FILENO, "Failed to fork\n", 16);    //if the fork fails, return 64
                return 64;
            }
            else{
                int status;    //wait for the child process to exit
                if(waitpid(pid, &status, 0) == -1){
                    perror("waitpid");
                    write(STDOUT_FILENO, "Failed to wait for child process\n", 35);    //if the wait fails, return 127
                    _exit(127);
                }
                if(WIFEXITED(status)){
                    return WEXITSTATUS(status);    //if the child process exited normally, return the exit status
                }
                else{
                    return 1;    //if the child process did not exit normally, return 1
                }
            }
        }
        else{
            write(STDOUT_FILENO, "Usage: ss_collect run [program]\n", 31);    //if the first argument is not "run", return 64
            return 64;
        }
    }
    write(STDOUT_FILENO, "Usage: ss_collect run [program]\n", 31);    //if the number of arguments is less than 3, return 64
    return 64;

}