*This project has been created as part of the 42 curriculum by joaooli2.*

# get_next_line

## Description

`get_next_line` is a C function that returns **one line at a time** from a file descriptor, so a text file (or standard input) can be read line by line with repeated calls:

```c
char *get_next_line(int fd);
```

- It returns the line that was read, **including the terminating `\n`**. The only exception is the last line of a file that doesn't end with `\n`.
- It returns `NULL` when there is nothing left to read, or when an error occurs.
- Only `read`, `malloc` and `free` are used. `libft`, `lseek` and global variables are not allowed.
- The size of the buffer passed to `read()` is set at compile time with `-D BUFFER_SIZE=n`. If the flag is omitted, the default is `42`.

The goal of the project is to learn how `static` variables let a function keep state between calls, and how to manage dynamic memory carefully (no leaks, no double frees) while reading from a file descriptor in chunks of unpredictable size.

### Files

| File | Content |
|---|---|
| `get_next_line.c` | `get_next_line()` and its static helpers (`ft_readline`, `ft_oneline`, `ft_rest`) |
| `get_next_line_utils.c` | `ft_strlen`, `ft_calloc`, `ft_findsep`, `ft_strjoin`, `ft_substr` |
| `get_next_line.h` | Prototypes, includes and the default `BUFFER_SIZE` |
| `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h` | Bonus: same function, able to handle several file descriptors at once |

### Bonus

The bonus version uses a **single static variable** and can read from several file descriptors in an interleaved way (for example fd 3, then 4, then 5, then 3 again) without losing track of where each one is.

## Instructions

### Compilation

The files must be compiled together with your own `main`. The `-D BUFFER_SIZE` flag is optional:

```bash
# mandatory part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c

# without the flag (default BUFFER_SIZE of 42)
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c

# bonus part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

The Makefile can also build a static library, `get_next_line.a`:

```bash
make          # mandatory part
make bonus    # bonus part
make clean    # remove object files
make fclean   # remove object files and the library
make re       # fclean + all
```

`make` and `make bonus` both produce `get_next_line.a`, and both versions define `get_next_line`. Run `make fclean` when switching from one to the other, so the library never contains both.

### Usage

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    line = get_next_line(fd);
    while (line)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return (0);
}
```

The caller owns each returned line and must `free` it. To read from standard input, pass `0` as the file descriptor.

### Testing suggestions

- Several `BUFFER_SIZE` values: `1`, `42`, `9999`, `10000000`.
- Files with a trailing `\n`, without one, empty files, and files made only of newlines.
- Very long lines, and lines much shorter than `BUFFER_SIZE`.
- Standard input and invalid file descriptors (`-1`, a closed fd).
- A leak checker such as `valgrind --leak-check=full`.
- Bonus: alternate calls between two or more open file descriptors.

## Algorithm

### Overview

The function keeps a **static pointer, `stash`**, that holds whatever has been read from the file descriptor but not yet returned. Each call does three things:

1. **Read until a line is available (`ft_readline`).** While `stash` has no `\n` in it and `read()` hasn't hit the end of the file, read `BUFFER_SIZE` bytes into a temporary buffer, null-terminate it, and append it to `stash` with `ft_strjoin`. The old `stash` is freed after each join.
2. **Extract the line (`ft_oneline`).** Copy everything from the start of `stash` up to and including the first `\n` (or up to the end of the string if there is none) with `ft_substr`. That copy is what gets returned.
3. **Keep the remainder (`ft_rest`).** Build a new `stash` made of what comes after the `\n`, and free the old one. If nothing follows the `\n`, `stash` becomes `NULL`.

When `read()` returns `0` and `stash` is empty, there is nothing more to return, so the function frees `stash` and returns `NULL`. If `read()` fails (`-1`), everything is freed and `NULL` is returned.

### Why this approach

- **It reads as little as possible.** The loop stops as soon as a `\n` is in `stash`. The whole file is never read up front, as the subject requires.
- **Any `BUFFER_SIZE` works.** A buffer larger than the line just leaves a remainder in `stash` for the next call. With `BUFFER_SIZE=1` the loop reads one byte at a time until it sees `\n`. The buffer is allocated with `BUFFER_SIZE + 1` bytes so there is always room for the terminating `\0`, and the loop condition `BUFFER_SIZE <= 0` is rejected up front.
- **It's simple to reason about for memory.** `stash` is always either `NULL` or a single heap-allocated string owned by the static variable. Every replacement frees the previous one, so there is exactly one place to check for leaks.
- **The default of 42 is a deliberate choice.** Each call allocates a temporary buffer of `BUFFER_SIZE + 1` bytes. A huge default (like 10 million) would allocate that much memory on every call, even to read a 10-character line.

### Trade-off

`ft_strjoin` copies the whole `stash` every time a new chunk is appended. For a very long line read with a very small `BUFFER_SIZE`, that makes the work grow roughly with the square of the line length divided by the buffer size. For normal text files and reasonable buffer sizes this is negligible, and the code stays short and easy to verify. A more complex structure (a linked list of chunks, or a growing buffer with doubled capacity) would avoid the repeated copying, at the cost of more code and more places for memory bugs.

### Bonus: multiple file descriptors

The single `stash` pointer can only remember one file's leftover text. The bonus replaces it with an array of pointers indexed by file descriptor:

```c
static char *stash[FD_MAX];   /* FD_MAX = 1024 */
```

- It is still **one** static variable, as the bonus requires.
- `stash[fd]` holds the leftover for that descriptor only, so reads on different descriptors can be interleaved freely.
- The helper functions already receive the stash as a parameter, so they are identical in both versions.
- `fd >= FD_MAX` is rejected with `NULL`, so a large descriptor number can never index outside the array.

## Resources

### References

- `man 2 read`, `man 3 malloc`, `man 3 free`, `man 2 open`
- [GNU C manual: static storage duration and `static` variables](https://www.gnu.org/software/c-intro-and-ref/manual/html_node/Static-Local-Variables.html)
- [Valgrind documentation](https://valgrind.org/docs/manual/manual.html) (memory leak checking)
- The 42 Norm and the `get_next_line` subject (version 14.3)

### Use of AI

AI was used as a learning tool in these parts of the project:

- **Explaining concepts:** how `static` variables keep state between calls, and why one array indexed by file descriptor satisfies "one static variable" in the bonus.
- **Reviewing and testing:** troubleshooting whenever testing utilities show errors.
- **Documentation:** formatting this README for a more professional look.
