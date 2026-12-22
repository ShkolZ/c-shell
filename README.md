# c-shell

A small Unix shell in C with its own line editor. It is an early prototype: it runs commands and a few builtins, and not much else yet.

## What it does

- Shows a prompt with the current directory and reads a line.
- Runs external programs by name, searching `PATH`, and waits for them to finish.
- Builtins: `cd` (including `cd` alone for `$HOME`, absolute paths, relative paths and `~`), `exit`, and `export NAME=value`.
- Line editing: typing, backspace, and left/right arrow keys, with the cursor staying correct when you edit in the middle of a line.

## How it works

The terminal is switched to raw mode with `termios` (canonical mode and echo off, `VMIN=1`), so the shell reads one byte at a time and draws the line itself. After each key it clears the line with an ANSI escape, reprints prompt and buffer, and moves the cursor back with `ESC [ n D`. Arrow keys arrive as three-byte escape sequences and are parsed by hand. The buffer is a fixed 1024 bytes.

Input is split on whitespace into an argument array. For an external command the shell calls `fork`. The child restores the original terminal settings, then `execvp`s, and exits with 127 if that fails. The parent `waitpid`s and puts the terminal back in raw mode. `exit` restores the terminal before leaving.

Source layout: `main.c` (loop and dispatch), `input.c` (line editor, tokenizer), `terminal.c` (raw/normal mode), `builtins.c`, `helpers.c` (string split, `pwd`).

## Building and running

```sh
make
./c-shell
```

`make run` builds, removes the object files and starts the shell. `make fclean` removes the build output. Needs gcc and a POSIX system; built with `-Wall -Wextra -Werror`.

## Status

Early. What works is listed above. What does not:

- No pipes, redirection, quoting, globbing, variable expansion or job control.
- `history` is an empty stub and the up/down arrow keys do nothing.
- No Ctrl-C or Ctrl-D handling. At end of input (Ctrl-D, or piped stdin) the main loop spins instead of exiting, so leave with `exit`.
- Known rough edges: `export` with an argument that has no `=` will crash, `~` handling in `cd` is only lightly tested, and the line buffer has no overflow check. Memory from `cd` path expansion is not fully cleaned up.
