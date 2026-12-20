#ifndef CSHELL_H
#define CSHELL_H

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

// Sets the terminal back to normal mode
void terminal_set_normal();
// Sets the terminal to raw mode
void terminal_set_raw();
// Returns current wd
char *pwd();

// INPUT
// Reads the input until ENTER
char *handleinput(char *prompt);
// Separates the input by whitespace
char **tokenize_input(char *input);

// BUILTINS
// Change directory
void builtin_cd(char **args);
// Exits from the program
void builtin_exit();

#endif