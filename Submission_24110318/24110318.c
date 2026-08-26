#include <stdio.h>      
#include <stdlib.h>     
#include <string.h>     
#include <unistd.h>     
#include <sys/types.h>  
#include <sys/wait.h>   
#include <signal.h>   
#include <stdbool.h>  
#include <termios.h>

pid_t child_pids[100];
int child_count = 0;

void handle_ctrl_q(int signal)
{
    for (int i = 0; i < child_count; i++)
    {
        kill(child_pids[i], SIGTERM);
    }

    _exit(0);
}

int main() {

    struct termios term;

    tcgetattr(STDIN_FILENO, &term);

    term.c_iflag &= ~(IXON | IXOFF);

    term.c_cc[VQUIT] = 17;

    tcsetattr(STDIN_FILENO, TCSANOW, &term);

    signal(SIGQUIT, handle_ctrl_q);

    char *argv[100];
    char input[1024];

    while (true) {
        // This will get the current working directory
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));

        // Prints the current prompt
        printf("24110318:%s$ ", cwd);

        // Taking input
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        // Now we will parse the input
        int argc = 0;
        char* token = strtok(input, " ");

        while (token != NULL)
        {
            argv[argc++] = token;
            token = strtok(NULL, " ");
        }

        argv[argc] = NULL;

        if (argc == 0)
        {
            continue;
        }

        if (strcmp(argv[0], "pwd") == 0)
        {
            printf("%s", cwd);
        }
        else if (strcmp(argv[0], "cd") == 0)
        {
            if (argc == 1)
            {
                // Tobe implemented
                chdir("/");
            }
            else if (argc == 2)
            {
                if (strcmp(argv[1], "..") == 0 || strcmp(argv[1], "../") == 0)
                {
                    chdir("..");
                }
                else if (strcmp(argv[1], ".") == 0)
                {
                    continue;
                }
                else 
                {
                    chdir(argv[1]);
                }
            }
        }
        else if (strcmp(argv[0], "exit") == 0)
        {
            exit(0);
        }
        else if (strcmp(argv[0], "echo") == 0)
        {
            if (argc == 1)
            {
                continue;
            }

            for (int i = 1; i < argc; i++)
            {
                printf("%s", argv[i]);

                if (i < argc - 1)
                {
                    printf(" ");
                }
            }
        }
        else if (strcmp(argv[0], "kill") == 0)
        {

            if (argc == 1)
            {
                printf("Not enough arguments");
            }
            else if (argc == 2)
            {
                pid_t pid = atoi(argv[1]);
                if (kill(pid, SIGTERM) == 0)
                {
                    printf("Killed sucessfully %d", pid);
                }
                else
                {
                    printf("Could not kill %d", pid);
                }
            }
            else
            {
                printf("Too many arguments");
            }
        }
        else
        {
            pid_t pid = fork();

            if (pid < 0)
            {
                printf("Fork was unsucessful");
            }
            else if (pid == 0)
            {
                execvp(argv[0], argv);

                perror("execvp");
                exit(1);
            }
            else
            {
                child_pids[child_count++] = pid;
                waitpid(pid, NULL, 0);
                child_count--;
            }
        }
        printf("\n");
    }

    return 0;
}