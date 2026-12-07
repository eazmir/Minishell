# *This project has been created as part of the 42 curriculum by eazmir.*

# Minishell

![Language](https://img.shields.io/badge/language-C-blue)
![42 Project](https://img.shields.io/badge/42-common%20core-black)

Minishell is a small Unix shell written in C as part of the 42 / 1337 Common Core curriculum. It recreates a subset of Bash functionality and explores how a shell parses user input, manages processes, and connects commands through file descriptors.

## Demo

![Screenshot showing the program](image/Minishell.png)

## Features

- Interactive prompt displaying the user and current working directory.
- Command history using GNU Readline.
- Tokenization, quote handling, syntax checking and environment variable expansion.
- Execution of external programs and built-in commands.
- Pipelines (`|`) connecting command input and output.
- Input (`<`), output (`>`), append (`>>`) and heredoc (`<<`) redirections.
- Environment management and command exit status tracking.
- Interactive signal handling for Ctrl-C, Ctrl-D (EOF) and Ctrl-\.

## Built-in commands

| Command | Description |
| --- | --- |
| `echo` | Print arguments to standard output. |
| `cd` | Change the working directory. |
| `pwd` | Display the current working directory. |
| `export` | Set or display exported environment variables. |
| `unset` | Remove environment variables. |
| `env` | Display the environment. |
| `exit` | Exit the shell. |

## Getting started

### Requirements

- A Unix-like environment (Linux recommended).
- A C compiler (`cc`) and Make.
- GNU Readline development headers and library.

On Debian or Ubuntu:

```bash
sudo apt install build-essential libreadline-dev
```

### Build and run

```bash
git clone https://github.com/eazmir/Minishell..git
cd Minishell.
make
./minishell
```

The Makefile builds the local `libft` and parsing libraries and links them with Readline. No additional library downloads are required for these local libraries.

### Makefile commands

| Command | Description |
| --- | --- |
| `make` | Build the shell. |
| `make clean` | Remove object files. |
| `make fclean` | Remove build artifacts and the executable. |
| `make re` | Clean and rebuild. |

## Usage examples

Run these commands inside Minishell:

```bash
pwd
echo "Hello, Minishell!"
ls -l | grep minishell
export PROJECT=Minishell
echo "$PROJECT"
echo "Hello" > output.txt
echo "World" >> output.txt
cat < output.txt
cat << EOF
Hello from heredoc
EOF
exit
```

## Architecture

```mermaid
flowchart TD
    A[Readline: user input] --> B[Tokenizer]
    B --> C[Syntax checking and parsing]
    C --> D[Command execution]
    D --> E[Built-in commands]
    D --> F[External processes]
    D --> G[Pipes and redirections]
    E --> H[Exit status / next prompt]
    F --> H
    G --> H
```

### Project structure

```text
Minishell./
├── Makefile
├── README.md
├── image/          # Demo screenshot
├── include/        # Shared headers
├── libft/          # Custom C utility library
├── parsing/        # Tokenization, parsing and expansion
└── src/
    ├── main.c      # Shell initialization and interactive loop
    ├── builtins/   # Built-in commands
    └── exec/       # Execution, pipes, redirections and signals
```

The shell reads input using Readline, parses it into command structures, and dispatches built-ins or external commands. Built-ins that need to change the shell's own state can execute in the parent process when appropriate. Child processes use file descriptor duplication to connect pipes and redirections.

## Technical concepts

- Unix process management and command execution.
- Inter-process communication through pipes.
- File descriptors and `dup2`.
- Environment variables and shell state.
- Signal handling and exit codes.
- Lexical analysis, parsing and syntax validation.
- Dynamic memory management in C.
- Modular code organization and static libraries.

## Scope

This is an educational implementation of a subset of a Unix shell, not a full Bash replacement. Examples describe intended functionality; complete Bash compatibility is not claimed.

## Contributors

Developed as a 42 / 1337 student project. See the [commit history](https://github.com/eazmir/Minishell./commits/main/) for contributions.
