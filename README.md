*This project has been created as part of the 42 curriculum by men-naim.*

# get_next_line

## Description

`get_next_line` is a function that returns the next line from a file descriptor each time it is called. Between calls, it keeps track of whatever was read past the newline, until EOF is reached.

The project pushed me to explore the following topics:

- **System I/O**
  - What file descriptors are
  - The contract of the `read` syscall: partial reads and offsets
  - Reading from stdin and from files

- **State management**
  - Persisting data across calls
  - Designing a stateful function that stays clear and readable

- **Memory management**
  - `malloc`/`free` discipline and leak prevention on every exit path
  - `BUFFER_SIZE` as a compile-time macro
  - NULL termination and off-by-one errors

- **String and buffer manipulation**
  - Searching for newlines and extracting lines

## Instructions

### Usage

Include the header, then call the function with an open file descriptor. Each call returns one line (including its `\n`, if present), or `NULL` on EOF or error. The caller must free every returned line.

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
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

To read from standard input instead, pass `0` as the file descriptor:

```c
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    char    *line;

    line = get_next_line(0);
    if (line != NULL)
    {
        printf("%s", line);
        free(line);
    }
    return (0);
}
```

For the bonus (multiple file descriptors at once), include the bonus header instead:

```c
#include "get_next_line_bonus.h"
```

### Compilation

Compile the function together with its utils file. `BUFFER_SIZE` can be set at compile time:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

Bonus:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line_bonus.c get_next_line_utils_bonus.c
```

## Approach

I followed the simple constraints given for this project that were mentioned in the subject.

For **Data structure** part, I used a static char pointer for the mandatory part & an array of static char pointers for the bonus part to preserve the lines extracted from the open files that are inferior or equal FD_MAX_OPEN (which is a macro defined in the bonus part header, given a default value of 1024 as the soft limit of the x86_64 Intel architecture).

For **Accessing the content**, the open files are read by BUFFER_SIZE at a time, that chunk is then appended to our tracker that is the static char pointer that persists on every call.

For **extracting lines**, the bytes stored are trimmed once a newline is found inclusively and if any bytes from the next line are left, they get preserved by getting pointed to by that static char pointer until they are used on the next function call.

For **Memory management**, the bytes are allocated at the heap, and once they serves their purpose they gets terminated by free().

For **Bonus part**, The algorithm is very much the same, they differ in the case of handling multiple open files and that's when an array of static char pointer is used.

## Resources

- [`read` syscall man page](https://man7.org/linux/man-pages/man3/read.3p.html)

- [`Linux file descriptors`](https://medium.com/@tharinduimalka915/linux-file-descriptors-ec945fd36893)

AI was used to look for theoretical resources and to help me get a profound understanding of such concepts, Everything was authored by me including this project description.
