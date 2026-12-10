*This project has been created as part of the 42 curriculum by roel-oua.*

# Get Next Line

## Description

Get Next Line (GNL) is a project that focuses on file handling, memory management, static variables, and low-level I/O operations in C.

The goal is to implement a function called `get_next_line()` that reads and returns one line at a time from a file descriptor.

Instead of reading an entire file at once, the function uses the `read()` system call to read data in chunks and preserves the remaining data between successive calls.

The project introduces important concepts such as:
- File descriptors.
- Static variables.
- Dynamic memory allocation.
- Buffer management.
- System calls and file I/O.

### Function Prototype

```c
char    *get_next_line(int fd);
```

### Return Value

- A string containing the next line, including `\n` if present.
- `NULL` when there is nothing left to read or an error occurs.

## Instructions

### Requirements

- Linux environment.
- C compiler (`cc`).

### Mandatory Part

The mandatory implementation reads from one file descriptor and preserves the remaining data between function calls using a static variable.

**Files:**
- `get_next_line.c`
- `get_next_line_utils.c`
- `get_next_line.h`

**Compilation:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

**Run:**

```bash
./gnl
```

### Bonus Part

The bonus implementation supports multiple file descriptors simultaneously. It maintains an independent reading state for each file descriptor while using only one static variable.

**Files:**
- `get_next_line_bonus.c`
- `get_next_line_utils_bonus.c`
- `get_next_line_bonus.h`

**Compilation:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

**Run:**

```bash
./gnl_bonus
```

### Buffer Size

`BUFFER_SIZE` determines the number of bytes requested by each `read()` call.

You can change it during compilation:

```bash
-D BUFFER_SIZE=1
-D BUFFER_SIZE=42
-D BUFFER_SIZE=9999
```

The project must compile both with and without the `-D BUFFER_SIZE` flag.

**Important:** Compile the mandatory and bonus implementations separately. Do not compile both implementations together because they define the same function names.

## Algorithm

The implementation uses a persistent remainder to preserve unread data between successive calls.

The general process consists of the following steps:

1. **Read:** Read data from the file descriptor using `read()` and a buffer of size `BUFFER_SIZE`.
2. **Append:** Combine the newly read data with the previously stored remainder.
3. **Extract:** Search for a newline character (`\n`) and extract the next line.
4. **Update:** Preserve any remaining characters after the extracted line for the next call.
5. **Return:** Return the extracted line to the caller.

If no newline is found, the function continues reading until it finds one or reaches EOF.

### Bonus Algorithm

The bonus implementation maintains separate reading states for different file descriptors. This allows calls to `get_next_line()` to alternate between file descriptors without losing their respective reading states or returning data from the wrong descriptor.

## Testing

A simple `main.c` can be used to test the `get_next_line()` function.

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

Create a `test.txt` file in the same directory, then compile and run:

**Mandatory:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o gnl

./gnl
```

**Bonus:**

Change the header to `get_next_line_bonus.h` and compile:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus

./gnl_bonus
```

## Resources

### Documentation and References

- [The Linux Programming Interface](https://man7.org/tlpi/) — Michael Kerrisk.
- [read() — Linux Manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [malloc() — Linux Manual](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [free() — Linux Manual](https://man7.org/linux/man-pages/man3/free.3.html)
- [open() — Linux Manual](https://man7.org/linux/man-pages/man2/open.2.html)
- [Static Variables in C](https://en.cppreference.com/w/c/language/storage_duration.html)

### AI Usage

AI tools were used as learning and reference support during the development of this project.

They helped with:
- Clarify C programming concepts, particularly static variables and memory management.
- Understand file descriptors and the behavior of the read() system call.
- Discuss possible algorithms and implementation approaches.
- Identify potential edge cases and improve testing strategies.
- Help structure and document the project in this README.

The implementation and understanding of the project were developed through individual practice, experimentation, debugging, and testing.
