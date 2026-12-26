#include "c_shell.h"

history_t history;

bool history_add(const char *line)
{
    if (history.count + 1 > history.cap)
    {
        if (history.cap > 0)
        {
            history.cap = history.cap * 2;
            history.entries = realloc(history.entries, history.cap * sizeof(char *));
        }
        else
        {
            history.entries = realloc(history.entries, sizeof(char *));
            history.cap = 1;
        }
        if (!history.entries)
            return false;
    }
    history.entries[history.count] = strdup(line);
    history.count++;
    return true;
}

void history_list()
{
    for (size_t i = 0; i < history.count; i++)
    {
        // puts(history.entries[i]);
        printf("%li  %s\n", i + 1, history.entries[i]);
    }
}