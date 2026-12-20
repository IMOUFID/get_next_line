*This project has been created as part of the 42 curriculum by imoufid.*

# get_next_line

## Description

`get_next_line()` is a C function that returns one line at a time from a
file descriptor. Each call returns the next line, including the trailing
`\n` (except for the last line if the file does not end with one), and
returns `NULL` when there is nothing left to read or when an error occurs.

The goal of the project is to learn about static variables, file
descriptors, `read()`, and dynamic memory management without leaks.

The mandatory part reads from a single file descriptor. The bonus part
handles several file descriptors at the same time, using a single static
variable.

## Instructions

The buffer size is optional: if `BUFFER_SIZE` is not given at compile time,
the default value defined in the header (42) is used.

Mandatory part:

    cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c

Bonus part:

    cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c

Usage (works with regular files, pipes and standard input):

    int fd = open("file.txt", O_RDONLY);
    char *line;
    while ((line = get_next_line(fd)))
    {
        printf("%s", line);
        free(line);
    }
    close(fd);

## Algorithm

A static pointer `stash` keeps the data that was read from the file
descriptor but not yet returned to the caller.

On each call to `get_next_line(fd)`:

1. `ft_read` reads `BUFFER_SIZE` bytes at a time and appends them to the
   stash (`str_join`) until the stash contains a `\n` or `read()` reaches
   the end of the file.
2. `ft_get_line` copies everything from the start of the stash up to and
   including the first `\n` into a new string, which is returned.
3. `ft_new_stash` builds a new stash containing only what comes after that
   `\n`, and frees the old one, so it is ready for the next call.

Why this approach:
- Reading only until a `\n` is found respects the "read as little as
  possible" requirement and avoids loading the whole file in memory.
- `read()` keeps its offset in the kernel and cannot go backwards, so the
  extra bytes read after the `\n` must be saved somewhere. The static
  stash keeps this state between calls, so no byte is lost or read twice,
  whatever the value of `BUFFER_SIZE` (1, 9999, 10000000...).
- Every allocation is freed on every error path (`malloc` failure,
  `read` error, end of file) to avoid leaks, and the stash is set back to
  `NULL` after being freed to avoid dangling pointers and double frees.

## Bonus

The bonus part is in `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`
and `get_next_line_bonus.h`.

It lets `get_next_line()` read from several file descriptors in turn,
without losing the reading state of each one. For example, it is possible
to call it on fd 3, then fd 4, then fd 5, then fd 3 again, and each call
returns the next line of the right file.

How it works:
- The single static variable is an array of pointers, one stash per file
  descriptor: `static char *stash[1048576];`.
- `stash[fd]` holds the unread data of that specific descriptor, so the
  algorithm is the same as the mandatory part, applied to `stash[fd]`
  instead of a single `stash`.
- `fd < 0` and `fd >= 1048576` are rejected (the function returns `NULL`)
  to never access the array out of bounds.

Why this approach:
- Using an array indexed by the fd gives direct access to the stash of a
  descriptor in constant time, with no list to search or clean up.
- It respects the constraint of using only one static variable.
- The trade-off is a fixed upper limit on the fd value (1048576, enough
  for the default limits of the system) and a static array of 8 MB
  (pointers only; the actual data is allocated with `malloc` when needed).

Example with two files read alternately:

    int fd1 = open("file1.txt", O_RDONLY);
    int fd2 = open("file2.txt", O_RDONLY);
    char *line;

    line = get_next_line(fd1);   /* 1st line of file1 */
    free(line);
    line = get_next_line(fd2);   /* 1st line of file2 */
    free(line);
    line = get_next_line(fd1);   /* 2nd line of file1 */
    free(line);

## Resources

- [`read()`](https://man7.org/linux/man-pages/man2/read.2.html)
- [`malloc()` and `free()`](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [`Static Variables in C`](https://www.geeksforgeeks.org/c/static-variables-in-c/)

### AI usage

AI was used to help debug memory errors (invalid frees, leaks, dangling
pointers) and to explain how file descriptors, `read()` and static
variables work.