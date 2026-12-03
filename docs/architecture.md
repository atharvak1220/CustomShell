# Architecture

The shell keeps interactive control flow, parsing, built-ins, process creation,
and file descriptor management in separate modules.

## Command flow

```text
Input
  ↓
Shell (prompt, input loop, dispatch)
  ↓
Parser (tokens and redirection)
  ↓
CommandLine (pipeline stages and background flag)
  ↓
Builtin / Executor
  ↓
Redirection and POSIX system calls
  ↓
Process
```

`CommandLine` contains a vector of `Command` stages and a background flag.
Today, the parser accepts exactly one stage and the executor waits for that
child. Keeping those fields in the interface gives future pipe and background
work a natural place to extend without making the interactive loop parse shell
syntax itself.

## Module responsibilities

- `shell.hpp` / `shell.cpp`: prompt, input, parser invocation, built-in lookup,
  and execution dispatch.
- `parser.hpp` / `parser.cpp`: convert whitespace-separated input and `<`, `>`,
  `>>` operators into a `CommandLine`; reject malformed and unsupported
  operators with an error.
- `builtins.hpp` / `builtins.cpp`: run `cd`, `pwd`, `exit`, `env`, and `export`
  in the shell process. `BuiltinResult` distinguishes unknown, handled, and
  exit requests.
- `executor.hpp` / `executor.cpp`: create external-command child processes,
  invoke `execvp`, report failures, and wait with `waitpid`.
- `redirection.hpp` / `redirection.cpp`: open redirection files, install them
  with `dup2`, and close temporary descriptors using a small RAII wrapper.
- `utils.hpp` / `utils.cpp`: reusable whitespace and string helpers.
- `main.cpp`: construct and run the shell.

## Current boundaries

The parser does not perform quoting, escaping, expansion, globbing, pipelines,
or background execution. A command stage stores its executable, arguments,
input/output paths, and append mode; a command line stores stages and a
background flag. Adding pipes will require teaching the parser to populate
multiple stages and the executor to connect them with pipes. Job control can
then build on executor process tracking.
