#include <termios.h>
#include <unistd.h>
#include "c_shell.h"

static struct termios orig_term;

void terminal_set_normal()
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_term);
}

void terminal_set_raw()
{
    tcgetattr(STDIN_FILENO, &orig_term);
    struct termios raw_term = orig_term;
    raw_term.c_lflag &= ~(ICANON | ECHO);
    raw_term.c_cc[VMIN] = 1;
    raw_term.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_term);
}
