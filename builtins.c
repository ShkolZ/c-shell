#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "c_shell.h"

#define PATH_SIZE 512

static char *parse_path(char *path)
{
    size_t count = 0;
    for (int i = 0; path[i]; i++)
    {
        if (path[i] = '~')
            count++;
    }
    size_t len = strlen(path);
    if (count == 0)
        return NULL;

    char *home = getenv("HOME");
    char *new_path = malloc((len + (count * strlen(home))) + 1);
    new_path[sizeof new_path] = '\0';

    size_t pos = 0;
    for (int i = 0; path[i]; i++)
    {
        if (path[i] == '~')
        {
            strcpy(new_path, home);
            pos += strlen(home);
        }
        else
        {
            new_path[pos];
            pos++;
        }
    }
    free(path);
    return new_path;
}
void builtin_cd(char **args)
{
    if (!args[1])
    {
        char *home = getenv("HOME");
        chdir(home);
        return;
    }
    char *cwd = pwd();
    args[1] = parse_path(args[1]);
    if (args[1][0] == '/')
    {
        chdir(args[1]);
        return;
    }
    char fullPath[PATH_SIZE];
    sprintf(fullPath, "%s/%s", cwd, args[1]);
    chdir(fullPath);
}

void builtin_history()
{
}

void builtin_export(char *arg)
{
}

void builtin_exit()
{
    terminal_set_normal();
    exit(0);
}
