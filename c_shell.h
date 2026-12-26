#ifndef CSHELL_H
#define CSHELL_H

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

typedef struct
{
    char **entries;
    size_t count;
    size_t cap;
} history_t;

extern history_t history;

/*          HISTORY         */
// Adds entry to history
bool history_add(const char *line);
// List all entries in history
void history_list();

// Sets the terminal back to normal mode
void terminal_set_normal();
// Sets the terminal to raw mode
void terminal_set_raw();

/*          HELPERS         */
// Returns current wd
char *pwd();
// Splits the string by the delimitor
char **strsplit(char *s, char *delim);
// Frees the string arr
void free_arr(char **arr);
//
size_t arrlen(void **arr);

/*          INPUT          */
// Reads the input until ENTER
char *handleinput(char *prompt);
// Separates the input by whitespace
char **tokenize_input(char *input);

// BUILTINS
// Change directory
void builtin_cd(char **args);
// Exits from the program
void builtin_exit();
// Exports the value to env
void builtin_export(char **args);
// Prints the history of commands
void builtin_history();

#endif