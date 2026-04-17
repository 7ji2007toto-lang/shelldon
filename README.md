# Minimal Unix Shell (C)

A lightweight Unix-like shell written in C, built from scratch to understand process control, piping, and signal handling at a low level.

## Features

* Custom shell prompt displaying current working directory
* Command execution using `fork()` and `execvp()`
* Basic signal handling (`SIGINT`)
* Built-in `cd` command
* Support for simple piping (`cmd1 | cmd2`)
* Command history via `readline`

## Demo

```bash
/home/user > ls
file1 file2 main.c

/home/user > ls | grep main
main.c

/home/user > cd ..
/home > 
```

## How It Works

### Command Parsing

* Input is read using `readline`
* Commands are tokenized manually (space-separated)
* Pipe (`|`) detection splits commands into two stages

### Execution Model

* Uses `fork()` to create child processes
* Executes commands with `execvp()`
* Parent process waits using `wait()`

### Piping

* A single pipe is supported (`cmd1 | cmd2`)
* Uses `pipe()` + `dup2()` to redirect:

  * `stdout` of first command → pipe
  * `stdin` of second command ← pipe

### Built-in Commands

* `cd [dir]`

  * Defaults to `/home/taha/` if no argument is provided
* `exit`

  * Terminates the shell

### Signal Handling

* `SIGINT` (Ctrl+C):

  * Shell ignores it (prints newline)
  * Child processes restore default behavior

## Build Instructions

### Requirements

* GCC or Clang
* `readline` / `editline` library

### Compile

```bash
gcc main.c -o shell -lreadline
```

> On some systems you may need:

```bash
gcc main.c -o shell -ledit
```

## Usage

Run the shell:

```bash
./shell
```

Then enter commands as you would in a normal terminal.

## Limitations

* Only supports a single pipe (`cmd1 | cmd2`)
* No support for:

  * Output/input redirection (`>`, `<`)
  * Background jobs (`&`)
  * Multiple pipes (`cmd1 | cmd2 | cmd3`)
* Minimal error handling
* Memory leaks possible (tokens not fully freed)

## Future Improvements

* Multiple pipe support
* Job control (foreground/background processes)
* Redirection (`>`, `<`, `>>`)
* Better parsing (quotes, escaping)
* Proper memory management
* Signal handling for job control (`SIGTSTP`, `SIGCHLD`)

## Motivation

This project was built to gain a deeper understanding of:

* Process creation and management
* File descriptors and I/O redirection
* Unix system calls
* Shell internals

## Author

Taha

---

