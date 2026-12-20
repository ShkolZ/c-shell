#include "c_shell.h"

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