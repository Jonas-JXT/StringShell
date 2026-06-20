# StringShell — C Learning Project Roadmap

## Project Overview

You will build **StringShell**: a mini command interpreter that runs in the terminal. You type a command at a prompt, the shell tokenizes the input into an argv-style array, dispatches to a handler function, and prints the result.

**This is a REPL** (Read → Eval → Print → Loop). It runs forever until you type `exit`.

```
shell> echo hello world
hello world
shell> upper hello world
HELLO WORLD
shell> reverse pointer
retniop
shell> history
1: echo hello world
2: upper hello world
3: reverse pointer
shell> exit
```

---

## Why This Project Hits Your Weak Points

| Weak area | Where you practice it |
|---|---|
| `char**` (pointer-to-pointer) | Tokenizer — splitting input into a `char**` token array |
| Pointer arithmetic | String commands — walking strings with `char *p` loops |
| Structs + struct arrays | Command registry, History struct |
| `malloc` / `free` | History buffer, token array, string copies |
| Error handling patterns | Bad commands, wrong arg counts, NULL guards |
| Compiler warnings | `-Wall -Wextra` required on every single compile |

---

## Compiler Flags (mandatory from day one)

```
gcc -Wall -Wextra -Wshadow -g -o shell shell.c
```

- `-Wall` — most common warnings
- `-Wextra` — extra checks on top
- `-Wshadow` — catches variable shadowing bugs
- `-g` — debug symbols (lets you inspect crashes)

**Rule:** never submit a compile with warnings you haven't read and understood. If you don't know what a warning means, look it up before suppressing it.

---

## Pointer Cheat Sheet (reference while building)

| Concept | Syntax |
|---|---|
| Pointer to a string | `char *str` |
| Fixed array of strings | `char *words[10]` |
| Dynamic array of strings | `char **tokens = malloc(n * sizeof(char*))` |
| Walk a string by pointer | `for (char *p = str; *p != '\0'; p++)` |
| Access nth token | `tokens[n]` — same as `*(tokens + n)` |
| Pointer to struct | `Command *cmd; cmd->name` |
| Function pointer (a function that takes `char**`) | `void (*handler)(char**)` |

---

## File Structure (target layout)

Start with everything in one file (`shell.c`). Only split into modules after Milestone 3 is working.

```
stringshell/
├── Makefile
├── shell.c           <- REPL main loop
├── tokenizer.c / .h  <- tokenize() and free_tokens()
├── commands.c / .h   <- command handlers + dispatch table
├── history.c / .h    <- History struct, add/print/free
└── utils.c / .h      <- upper, lower, reverse, trim, count
```

---

## Milestones

---

### Milestone 1 — The REPL Loop

**Goal:** Get the read-eval-print loop running with a bare echo command.

**What to build:**
- Print a prompt: `shell> `
- Read a line with `fgets()` into a fixed-size char buffer
- Strip the trailing `\n` that `fgets` leaves
- Print the line back (echo behaviour)
- Detect the string `"exit"` and break out of the loop cleanly

**Questions to answer before writing any code:**
- What size should your input buffer be? What happens if the user types more characters than the buffer holds?
- `fgets` vs `scanf` — why is `fgets` safer for reading a line of unknown length?
- How do you strip the trailing newline? Hint: look at `strchr` and `strlen`. What does `strchr(buf, '\n')` return?
- What does `fgets` return when the user hits Ctrl+D (EOF)? How should you handle that?

**Milestone complete when:**
You can run `./shell`, type anything, see it echoed, type `exit`, and the program exits cleanly with no warnings at compile time.

---

### Milestone 2 — The Tokenizer *(the `char**` exercise)*

**Goal:** Split the input string into an array of string pointers — the core pointer challenge of the whole project.

**What to build:**

A function with this signature:
```c
char **tokenize(char *input, int *count);
```

Given `"upper hello world"`, it should produce:
```
tokens[0] → "upper"
tokens[1] → "hello"
tokens[2] → "world"
tokens[3] → NULL      <- sentinel, argv convention
*count = 3
```

Also build:
- `void free_tokens(char **tokens)` — frees the array
- `void print_tokens(char **tokens)` — debugging helper

**Questions to answer before writing any code:**
- What type does `tokenize` return, and why?
- How do you allocate an array of `n` pointers on the heap? What's the correct `sizeof` argument?
- `strtok` modifies the original string — what does it replace delimiters with? Is that a problem if `input` is your main input buffer that you reuse?
- Why is `tokens[3] = NULL` useful? (Hint: how does the real `argv` in `main` signal its end?)
- What is the difference between `tokens[i]` and `*(tokens + i)`? Are they the same?

**Milestone complete when:**
`tokenize("upper hello world", &count)` returns a `char**` where `tokens[0]` is `"upper"`, `tokens[1]` is `"hello"`, etc., and you can iterate them without going out of bounds.

---

### Milestone 3 — Command Dispatch

**Goal:** Route commands to handler functions using a struct array (dispatch table).

**What to build:**
- A `Command` struct — you design the fields
- An array of `Command` structs (the command table)
- Handler functions: `cmd_echo`, `cmd_help`, `cmd_exit`
- A `dispatch(char **tokens)` function that looks up `tokens[0]` in the table and calls the matching handler

**The struct to design yourself:**
```c
typedef struct {
    /* what fields do you need here?
       think: what does a command have?
       a name? something to call? a description for help? */
} Command;
```

**Handler function signature (all handlers must match):**
```c
void cmd_echo(char **tokens);
void cmd_help(char **tokens);
/* etc. */
```

**Questions to answer before writing any code:**
- What is a function pointer? How do you declare a field in a struct that holds a pointer to a function taking `char**`?
- How does `dispatch` compare `tokens[0]` to the command name? Which string comparison function do you use and why not `==`?
- What should `dispatch` do when no command matches? Return an error? Print a message?
- What should `cmd_echo` print? (`tokens[0]` is the command name — you probably don't want that in the output.)

**Milestone complete when:**
`echo hello world` prints `hello world`. `help` lists available commands. An unknown command prints `unknown command: xyz`. No crashes on empty input.

---

### Milestone 4 — String Manipulation Commands

**Goal:** Implement commands that walk strings using pointer arithmetic (not index-based loops).

**Commands to implement:**

| Command | Example | Behaviour |
|---|---|---|
| `upper <text>` | `upper hello` | prints `HELLO` |
| `lower <TEXT>` | `lower HELLO` | prints `hello` |
| `reverse <text>` | `reverse pointer` | prints `retniop` |
| `count <text>` | `count hello world` | prints `chars: 11, words: 2` |
| `trim <text>` | (internal use) | strips leading/trailing spaces |

**Rules:**
- You **must** implement these using a pointer walk, not an index. This form is required:
  ```c
  for (char *p = str; *p != '\0'; p++) { /* ... */ }
  ```
- Modifying characters in-place is the goal (e.g. `*p = toupper(*p)`).

**Questions to answer for each command:**
- `upper`/`lower`: where do `toupper()` and `tolower()` live? What header?
- `reverse`: try the two-pointer technique — one pointer at the start, one at the end, swap and move inward. Can you do the swap without a temporary variable? (You can, with XOR — but understand why it works.)
- `count` words: how do you detect the boundary between words? What about multiple consecutive spaces? Leading/trailing spaces?
- `trim`: think about returning a pointer *into* the existing string rather than allocating a new one. How does moving a `char*` forward skip leading spaces?

**Milestone complete when:**
All 5 commands work correctly. Each string operation uses pointer-walking syntax, verified by code review with your senior developer (me).

---

### Milestone 5 — Dynamic Command History

**Goal:** Store past commands on the heap and recall them with a `history` command.

**What to build:**
- A `History` struct (you design it — it needs to hold a list of strings and a count)
- `void history_add(History *h, const char *line)` — copies and stores the line
- `void history_print(const History *h)` — prints numbered list
- `void history_free(History *h)` — frees all memory
- A `history` command wired into your dispatch table

**Questions to answer before writing any code:**
- When you store a command string in history, do you store the pointer to your input buffer, or a **copy**? What happens to the input buffer next loop iteration?
- What does `strdup()` do? Write its implementation yourself — it is just `malloc` + `strcpy`. What does it return if `malloc` fails?
- When freeing `History`: you need to free each individual string *before* freeing the array of pointers. Why? What happens if you free the array first?
- How do you grow the array as more commands are added? Stack array with a fixed max, or `realloc`?

**Milestone complete when:**
Type 5 commands, type `history`, see all 5 listed with numbers. No memory leaks — verify with Valgrind on Linux/WSL, or Dr. Memory on Windows.

---

### Milestone 6 — Robustness & Error Handling

**Goal:** Make the shell impossible to crash with bad input.

**What to add:**
- Argument count validation inside every command handler
  - e.g. `upper` needs at least 1 argument after the command name
  - Print a usage hint when wrong: `usage: upper <text>`
- `NULL` pointer checks before any dereference
- A consistent error helper: `void shell_error(const char *msg)`
- Guard against empty input (user just pressed Enter)
- Check the return value of `malloc` — what do you do if it returns `NULL`?

**Error handling pattern to follow (decide on one and use it everywhere):**
```
if (something_bad) {
    shell_error("descriptive message");
    return;   /* or return -1, or exit — pick one and be consistent */
}
```

**Questions to answer:**
- Where is the earliest you can catch a bad argument count — before dispatch, in dispatch, or in the handler?
- What compiler warning does `-Wformat` catch? Trigger it deliberately: write a `printf` with the wrong format specifier and read the warning output.
- What is undefined behaviour (UB)? Give one example from what you have built so far that could be UB.

**Milestone complete when:**
No input can crash the shell. Every error prints a clear message and the loop continues. Zero compiler warnings with `-Wall -Wextra`.

---

## Optional Bonus Challenges (after Milestone 6)

- **Quoted strings:** `echo "hello world"` should treat `hello world` as a single token
- **Command aliases:** `alias hi echo hello` stores a shortcut
- **Pipe-style chaining:** `upper hello | reverse` — output of one command feeds the next
- **Script mode:** read commands from a file instead of stdin (`./shell script.txt`)

---

## How We Will Work Together

- After each milestone you show me what you built and I review it.
- I will ask you questions, not fix your code for you.
- If you are stuck, tell me specifically *where* you are stuck and what you have already tried. Then I will give you a hint, not the answer.
- Read every compiler warning before asking me what it means — make your best guess first.
