#include "c_shell.h"
#include <strings.h>
#include <string.h>
#include <ctype.h>

#define BUFF_SIZE 1024

typedef struct
{
    char buff[BUFF_SIZE];
    size_t len;
    size_t cursor_pos;

} line_t;

static void draw_line(char *prompt, line_t *line)
{
    write(STDOUT_FILENO, "\r", 1);
    write(STDOUT_FILENO, "\x1b[K", 3);
    write(STDOUT_FILENO, prompt, strlen(prompt));
    write(STDOUT_FILENO, line->buff, line->len);

    if (line->cursor_pos < line->len)
    {
        char seq[32];
        int n = snprintf(seq, sizeof seq, "\x1b[%liD", line->len - line->cursor_pos);
        write(STDOUT_FILENO, seq, n);
    }
}

char *handleinput(char *prompt)
{
    line_t line = {"", 0, 0};

    char c;
    write(STDOUT_FILENO, prompt, strlen(prompt));
    while (read(STDIN_FILENO, &c, 1) == 1)
    {
        if (c == '\n' || c == '\r')
        {
            line.buff[line.len] = '\n';
            write(STDOUT_FILENO, "\n", 1);
            break;
        }

        // a
        else if (c == 127 || c == '\b')
        {
            if (line.len != line.cursor_pos && line.cursor_pos > 0)
            {
                int n = line.len - (line.cursor_pos - 1);
                memmove(&line.buff[line.cursor_pos - 1], &line.buff[line.cursor_pos], n);
            }
            if (line.cursor_pos > 0 && line.len > 0)
            {
                line.cursor_pos--;
                line.len--;
            }
        }
        else if (c == 27)
        {
            char seq[2];
            if (read(STDIN_FILENO, &seq[0], 1) != 1)
                break;
            if (read(STDIN_FILENO, &seq[1], 1) != 1)
                break;
            if (seq[0] == '[')
            {
                switch (seq[1])
                {
                case 'A': // up
                    break;
                case 'B': // down
                    break;
                case 'C': // right
                    if (line.cursor_pos < line.len)
                        line.cursor_pos++;
                    break;
                case 'D': // left
                    if (line.cursor_pos > 0)
                        line.cursor_pos--;
                    break;
                }
            }
        }
        else
        {
            if (line.cursor_pos < line.len)
                memmove(&line.buff[line.cursor_pos + 1], &line.buff[line.cursor_pos], line.len - line.cursor_pos);
            line.buff[line.cursor_pos] = c;
            line.cursor_pos++;
            line.len++;
        }
        draw_line(prompt, &line);
    }
    return strndup(line.buff, line.len);
}

char **tokenize_input(char *input)
{
    return strsplit(input, NULL);
}