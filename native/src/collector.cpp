#define _POSIX_C_SOURCE 200809L
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <stdio.h>
//ss_collect run [arg of program]
int main(int argc, char** argv){
    if (argc >= 3){
        if (strcmp(argv[1], "run") == 0)
        {
            int pid = fork();
            if (pid == 0)
            {
                execvp(argv[2], &argv[2]);
                perror("execvp");
                write(STDOUT_FILENO, "Failed to execute program\n", 27);
                _exit(127);
            }
            else if (pid == -1)
            {
                write(STDOUT_FILENO, "Failed to fork\n", 16);
                return 64;
            }
            else{
                int status;
                if(waitpid(pid, &status, 0) == -1){
                    perror("waitpid");
                    write(STDOUT_FILENO, "Failed to wait for child process\n", 35);
                    _exit(127);
                }
                if(WIFEXITED(status)){
                    return WEXITSTATUS(status);
                }
                else{
                    return 1;
                }
            }
        }
        else{
            write(STDOUT_FILENO, "Usage: ss_collect run [program]\n", 31);
            return 64;
        }
    }
    write(STDOUT_FILENO, "Usage: ss_collect run [program]\n", 31);
    return 64;

}