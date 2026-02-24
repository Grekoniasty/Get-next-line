# get_next_line

A 42 School project implementing a function that reads a single line from a file descriptor — one call at a time. Works with files and standard input.

---

## Prototype

```c
char *get_next_line(int fd);
```

Returns the next line (including the trailing `\n`) from the given file descriptor, or `NULL` on EOF or error. The returned string is heap-allocated and must be freed by the caller.

---

## How it works

A static buffer retains leftover data between calls. Each invocation reads in chunks of `BUFFER_SIZE` bytes, appends to the remainder, extracts the first complete line, and saves what's left for the next call.

---

## Files

| File | Description |
|---|---|
| `get_next_line.c` | Core logic |
| `get_next_line_utils.c` | Helper functions |
| `get_next_line.h` | Header |

---

## Compilation

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

`BUFFER_SIZE` can be set at compile time. Defaults to `42` if not specified.
