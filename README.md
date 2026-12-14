*This project has been created as part of the 42 curriculum by meljalla.*

# get_next_line

## Description

`get_next_line` is a C function that returns one line at a time from a file descriptor.

```c
char *get_next_line(int fd);
```

It returns the line, including the `\n` if there is one, or `NULL` when there is nothing left to read or an error occurs. The goal of the project is to learn about static variables.

## Instructions

Include the header in your program:

```c
#include "get_next_line.h"
```

Compile it with your own `main.c`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
./gnl
```

`BUFFER_SIZE` is the number of bytes `read()` asks for on each call.

### Usage

```c
int fd = open("test.txt", O_RDONLY);
char *line;

if (fd < 0)
    return (1);
while ((line = get_next_line(fd)) != NULL)
{
    printf("%s", line);
    free(line);
}
close(fd);
```

This example needs `<fcntl.h>`, `<stdio.h>`, `<stdlib.h>` and `<unistd.h>`. It shows how to call the function and is not written to the Norm.

## Bonus

Handles multiple file descriptors at the same time, using only one static variable.

Files: `get_next_line_bonus.c`, `get_next_line_bonus.h`, `get_next_line_utils_bonus.c`

Include `get_next_line_bonus.h`, then compile with your own `main.c`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
./gnl_bonus
```

## Algorithm

A static "stash" holds the characters that were read but not yet returned.

1. **Read:** call `read()` with `BUFFER_SIZE` until the stash contains a `\n`, or there is nothing left to read.
2. **Store:** add each new chunk to the end of the stash.
3. **Extract:** copy the stash up to and including the first `\n` (or all of it at end of file) and return that line.
4. **Keep the rest:** save what comes after the line for the next call.

**Why this approach:** one `read()` can return more than one line. A static variable keeps the extra characters between calls, and stopping at the first newline avoids reading the whole file at once.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- [File descriptor (Wikipedia)](https://en.wikipedia.org/wiki/File_descriptor)
- [Static variable (Wikipedia)](https://en.wikipedia.org/wiki/Static_variable)

**AI usage:** AI helped me understand concepts such as file descriptors, `read()`, static variables and memory management. It was also used to structure and write parts of this README, including the algorithm section.
