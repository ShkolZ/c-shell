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
        if (path[i] == '~')
            count++;
    }
    size_t len = strlen(path);
    if (count == 0)
        return path;

    char *home = getenv("HOME");
    char *new_path = malloc((len + (count * strlen(home))) + 1);
    if (!new_path)
        return NULL;
    new_path[sizeof new_path] = '\0';

    size_t pos = 0;
    for (size_t i = 0; path[i]; i++)
    {
        if (path[i] == '~')
        {
            strcpy(new_path, home);
            pos += strlen(home);
        }
        else
        {
            new_path[pos] = path[i];
            pos++;
        }
    }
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
    char *parsed_path = parse_path(args[1]);
    if (!parsed_path)
        return;

    if (parsed_path[0] == '/')
    {
        int status = chdir(parsed_path);
        if (status < 0)
        {
            puts("cd: couldn't find directory");
            free(parsed_path);
        }
        return;
    }
    char fullPath[PATH_SIZE];
    sprintf(fullPath, "%s/%s", cwd, parsed_path);
    int status = chdir(fullPath);
    if (status < 0)
        puts("cd: couldn't find directory");
    free(parsed_path);
}

void builtin_history()
{
}

void builtin_export(char **args)
{
    if (!*args)
    {
        puts("export: no arguments provided");
        return;
    }
    for (size_t i = 0; args[i]; i++)
    {
        char *arg = args[i];
        char **split = strsplit(arg, "=");
        if (!split)
        {
            puts("export: couldn't allocate");
            return;
        }
        if (arrlen((void **)split) < 2)
        {
            puts("export: invalid argument (NAME=VAL)");
            free_arr(split);
            return;
        }
        puts("export here");
        char *name = split[0];
        puts("export here2");
        char *val = split[1];
        puts("export here 3");
        setenv(name, val, 1);
        free_arr(split);
    }
}

void builtin_exit()
{
    terminal_set_normal();
    exit(0);
}
