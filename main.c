#include <stdbool.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>
#include "c_shell.h"

void free_arr(char **arr)
{
    for (size_t i = 0; arr[i]; i++)
    {
        free(arr[i]);
    }
    free(arr);
}

int main()
{
    terminal_set_raw();
    char prompt[128];
    while (true)
    {
        char *curDir = pwd();
        sprintf(prompt, "%s > ", curDir);
        char *input = handleinput(prompt);
        char **tokens = tokenize_input(input);

        if (!tokens[0])
        {
            continue;
        }
        else if (strcmp(tokens[0], "cd") == 0)
        {
            builtin_cd(tokens);
        }
        else if (strcmp(tokens[0], "exit") == 0)
        {
            builtin_exit();
        }
        else
        {
            pid_t pid = fork();
            if (pid == 0)
            {
                terminal_set_normal();
                execvp(tokens[0], tokens);
                perror(tokens[0]);
                _exit(127);
            }
            int status;
            waitpid(pid, &status, 0);
            terminal_set_raw();
        }
        free(curDir);
        free_arr(tokens);
        free(input);
    }
}