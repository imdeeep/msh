## msh — C++ Shell

`msh` is a small, educational Unix-like shell written in C++17. It implements a basic interactive REPL (read–eval–print loop) with:

- A custom prompt that shows the current directory
- A simple whitespace tokenizer (parser)
- A few built-in commands (`cd`, `pwd`, `help`, `exit`)
- External command execution via `fork()` + `execvp()`
- Basic pipelines using `|` (e.g. `ls | wc -l`)

---

## Architecture / Flow Diagram

The high-level flow is captured here:

![msh flow](flow.png)

---

## How It Works (End-to-End Flow)

At runtime, the program goes through these stages:

1. **Entry**: `main()` constructs a `msh::Shell` and calls `Shell::run()`.
2. **Shell initialization**:
   - The shell process ignores `Ctrl+C` by installing `signal(SIGINT, SIG_IGN)`.
3. **REPL loop** (repeats until `exit`):
   - Print the prompt (`msh/<cwd-last-segment>>`)
   - Read a full line from `stdin`
   - If the line is exactly `exit`, print a message and stop
   - Parse the line into tokens (split on whitespace)
   - If it’s a built-in command, run it in the shell process and continue
   - Otherwise execute it as an external program:
     - If there’s no `|`, run one process
     - If there are `|` tokens, set up a pipeline of processes connected by pipes

### Signal behavior (`Ctrl+C`)

- The **shell** ignores `SIGINT` so `Ctrl+C` doesn’t kill your shell.
- Each **child process** restores default `SIGINT` handling (`SIG_DFL`), so `Ctrl+C` can interrupt the running program.

This matches how many real shells behave.

---

## Project Layout (Which File Does What)

### Entry + REPL

- `src/main.cpp` — Program entry point; runs the shell.
- `include/shell.h`, `src/shell.cpp` — The shell REPL:
  - Builds the prompt (uses `getcwd()`)
  - Reads a line (via `readInput()`)
  - Checks `exit`
  - Calls `Parser::parse()`
  - Dispatches to `Builtins::handle()` or `Executor::execute()`

### Input

- `include/input.h`, `src/input.cpp` — `readInput()` reads one full line using `std::getline(std::cin, ...)`.

### Parsing

- `include/parser.h`, `src/parser.cpp` — Converts the raw input string into `std::vector<std::string>` tokens using `std::stringstream`.

Important: this is a **whitespace tokenizer**, not a full shell parser.

### Built-ins

- `include/builtins.h`, `src/builtins.cpp` — Handles built-in commands inside the shell process:
  - `cd [dir]` — calls `chdir()`; if no argument uses `HOME`
  - `pwd` — prints current directory using `getcwd()`
  - `help` — prints help text

Why built-ins must run “in-process”: for example, `cd` must change the *shell’s* working directory, so it cannot be executed as a separate child process.

### External command execution + pipes

- `include/executor.h`, `src/executor.cpp` — Runs non-built-in commands:
  - **Simple command** (no pipe):
    - Build `argv` array
    - `fork()`
    - Child: `execvp()`
    - Parent: `waitpid()`
  - **Pipeline** (contains `"|"` tokens):
    - Split tokens into stages (commands) separated by `"|"`
    - For each stage:
      - `pipe()` (except for last stage)
      - `fork()`
      - Child:
        - `dup2()` to wire stdin/stdout to pipe ends
        - `execvp()`
      - Parent:
        - Close unused pipe ends
    - Parent: `wait()` for all children

---

## Build & Run

### Requirements

- A Unix-like environment (macOS / Linux)
- `g++` with C++17 support
- `make`

Note: the `makefile` links with `-lreadline -lcurl`, but the current code does not use those libraries. If your system doesn’t have them installed, you can either install them or remove those linker flags.

### Build

```sh
make
```

Binary output:

- `build/msh`

### Run

```sh
./build/msh
```

---

## Usage

### Built-in commands

- `cd [dir]` — change directory (`cd` with no args goes to `$HOME`)
- `pwd` — print current directory
- `help` — show built-in help
- `exit` — exit the shell

### External commands

Anything that is not a built-in is executed using the system `PATH` (via `execvp()`), for example:

```sh
ls
echo hello
cat hello.txt
```

### Pipelines (`|`)

Pipelines are supported, for example:

```sh
ls | wc -l
cat hello.txt | tr a-z A-Z
```

Important: because parsing is whitespace-based, the pipe must be a separate token:

- Works: `ls | wc`
- Does not work: `ls|wc`

---

## Limitations (By Design)

This is a learning shell, not a full POSIX shell:

- No quoting or escaping (`"..."`, `'...'`, `\`), so strings with spaces won’t work like in Bash/Zsh
- No environment variable expansion (`$HOME`), globbing (`*.cpp`), command substitution, etc.
- Minimal error handling and no job control (`&`, foreground/background)

---

## Tips for Understanding the Code Quickly

If you want to trace one command end-to-end, start here:

1. `src/main.cpp` → `Shell::run()`
2. `src/shell.cpp`:
   - prompt + read
   - parse into tokens
   - built-in dispatch vs executor
3. `src/builtins.cpp` for `cd/pwd/help`
4. `src/executor.cpp` for `fork/exec` and the pipe loop (`pipe()`, `dup2()`, `wait()`)

---

## Clean

```sh
make clean
```
