# CustomShell

CustomShell is a small interactive Unix/Linux shell written in C++17. It
provides a prompt, a few built-in commands, external program execution, and
basic file redirection using POSIX system calls.

## Architecture

Input is read by `Shell`, converted to a structured `CommandLine` by `Parser`,
then dispatched to `Builtins` or `Executor`. The executor forks a child,
applies file redirection, starts the external program with `execvp`, and waits
for it with `waitpid`. See [docs/architecture.md](docs/architecture.md) for
module details and the command flow.

## Project structure

```text
CustomShell/
├── src/
│   ├── main.cpp
│   ├── shell.cpp
│   ├── parser.cpp
│   ├── executor.cpp
│   ├── builtins.cpp
│   ├── redirection.cpp
│   └── utils.cpp
├── include/
│   ├── shell.hpp
│   ├── parser.hpp
│   ├── executor.hpp
│   ├── builtins.hpp
│   ├── redirection.hpp
│   └── utils.hpp
├── tests/
│   ├── parser_tests.cpp
│   ├── builtin_tests.cpp
│   └── execution_tests.cpp
├── docs/
│   └── architecture.md
├── Makefile
├── README.md
├── .gitignore
└── LICENSE
```

## Requirements

- Linux or another POSIX-compatible operating system
- GNU Make
- A C++17-compatible compiler (for example, `g++`)

## Build and run

Build the shell:

```sh
make
```

Run it:

```sh
make run
```

Or launch the binary directly:

```sh
./custom-shell
```

Use `exit` or press `Ctrl+D` to leave the shell. Remove generated binaries and
object files with:

```sh
make clean
```

## Supported commands

Built-ins run in the shell process:

- `pwd` — print the current working directory
- `cd <directory>` — change the current working directory
- `env` — print environment variables
- `export VARIABLE=value` — set or replace an environment variable
- `exit` — leave the shell

Other commands are resolved through `PATH` and run as external processes. For
example:

```text
ls
ls -la
cat file.txt
grep something file.txt
```

## Redirection

External commands support:

- `command < input.txt` — read standard input from a file
- `command > output.txt` — create or truncate standard output file
- `command >> output.txt` — append standard output to a file

Examples:

```text
ls > output.txt
ls >> output.txt
cat < input.txt
cat < input.txt > copy.txt
```

## Tests

Build and run the lightweight C++ test programs with:

```sh
make test
```

The suites cover command parsing and invalid syntax, built-in command behavior,
external process execution, and input/output redirection.

## Current limitations

This is a learning project, not a complete Bash replacement. Arguments are
split on whitespace; quoting, escaping, environment-variable expansion, and
wildcard expansion are not implemented. Pipes and background execution are
recognized as unsupported syntax. Redirection is currently applied to
external commands; built-in output is not redirected.

## Roadmap

1. **Foundation (current):** modular shell, parser, built-ins, and redirection.
2. **Pipelines and background execution:** `|`, multiple pipe stages, and `&`.
3. **Job control:** signal handling, `fg`, `bg`, and `jobs`.
4. **Interactive conveniences:** command history, arrow-key navigation, and
   tab completion.
5. **Shell syntax:** environment expansion, quoting, escaping, and wildcard
   expansion.

The `CommandLine` representation already stores command stages and a
background flag to provide an extension point for pipeline and job-control
work. Those features are not implemented yet.

## License

This project is distributed under the MIT License; see [LICENSE](LICENSE).
