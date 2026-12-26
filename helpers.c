#include "c_shell.h"
#include <string.h>
#include <ctype.h>

char *pwd(void)
{
    char *buf = getcwd(NULL, 0);
    if (!buf)
    {
        perror("getcwd");
        return NULL;
    }
    return buf;
}

void free_arr(char **arr)
{
    if (arr)
    {
        for (size_t i = 0; arr[i]; i++)
        {
            if (arr[i])
                free(arr[i]);
        }
        free(arr);
    }
}

size_t arrlen(void **arr)
{
    size_t i;
    for (i = 0; arr[i]; i++)
        ;
    return i;
}

static size_t count_words(char *s, char *delim)
{
    size_t count = 0;
    if (!delim || strcmp(delim, " ") == 0)
    {
        if (!isspace(s[0]))
            count++;
        for (size_t i = 0; s[i]; i++)
        {
            if (!isspace(s[i]) && isspace(s[i - 1]))
                count++;
        }
        return count;
    }
    else
    {
        size_t i = 0;
        while (s[i])
        {
            if (strncmp(&s[i], delim, strlen(delim) == 0))
            {
                count++;
                i += strlen(delim);
                continue;
            }
            i++;
        }
        return count;
    }
}

char **strsplit(char *s, char *delim)
{
    if (!delim)
        delim = " ";
    size_t count = count_words(s, delim);
    char **tokens = malloc(sizeof(char *) * (count + 1));
    if (!tokens)
        return NULL;
    tokens[count] = NULL;

    char *token = strtok(s, delim);
    if (!token)
        return tokens;
    int pos = 0;
    while (token)
    {
        tokens[pos] = strdup(token);
        token = strtok(NULL, delim);
        pos++;
    }

    return tokens;
}