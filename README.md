*This project has been created as part of the 42 curriculum by arozados.*

# Description

**get_next_line** is a project from the 42 School curriculum whose main objective is to develop a function capable of reading a file or input stream line by line.

The function `get_next_line()` reads from a file descriptor and returns one line at a time, including the newline character (`\n`) when present. Each time the function is called, it continues reading from where it stopped during the previous call.

The main challenge of this project is managing memory dynamically and preserving unread data between function calls.

The project introduces important concepts such as:

- File descriptors.
- Reading files using `read()`.
- Static variables.
- Dynamic memory allocation.
- String manipulation.
- Buffer management.

# Instructions

## Compilation

The project includes a Makefile that compiles all `.c` files in the current directory.

To compile the project, execute:

    make

The Makefile uses the following configuration:

- **NAME:** `get_next_line_main`
- **CC:** `cc`
- **CFLAGS:** `-g -Wall -Wextra -Werror -D BUFFER_SIZE=1`

The `BUFFER_SIZE` macro determines how many bytes are read in each call to `read()`.

The default value in this project is `1`, but it can be modified in the Makefile.

To recompile the project from scratch:

    make re


## Execution

The executable generated is:

    ./get_next_line_main

The provided `main.c` opens a file named `test.html` in read-only mode and calls `get_next_line()` three times to retrieve and display its contents line by line.

The main uses the following functions:

- `open()` to open the file.
- `get_next_line()` to retrieve each line.
- `printf()` to display the returned strings.
- `free()` to release the allocated memory.

Make sure that `test.html` exists in the same directory as the executable.

# Algorithm

## Selected Algorithm

The project uses a buffered reading algorithm combined with a static variable to preserve data between function calls.

The main idea is to read a file in small chunks, store the information temporarily, and return complete lines whenever a newline character is found.

A static variable is particularly important because it allows the function to remember unread data between successive calls to `get_next_line()`.

## Why Use a Static Variable?

A static variable allows the function to preserve information between calls without requiring the user to manage an additional data structure.

This is essential because `get_next_line()` must remember characters that have already been read from the file descriptor but do not yet form a complete line.

Without this mechanism, unread characters could be lost between calls, making it impossible to correctly reconstruct lines.

## Algorithm Justification

I have use join and split to make my life easier, and i have manage the memory properly, sadly i dont know how to free the alacate memery of line variable. 

# Resources

## Documentation

The following resources were useful for understanding the concepts involved in this project:

- [read() - Linux Manual Page](https://man7.org/linux/man-pages/man2/read.2.html)
- [open() - Linux Manual Page](https://man7.org/linux/man-pages/man2/open.2.html)
- [malloc() - Linux Manual Page](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [free() - Linux Manual Page](https://man7.org/linux/man-pages/man3/free.3.html)
- [Static Variables in C](https://en.cppreference.com/w/c/language/storage_duration)

## Artificial Intelligence (AI) Usage

Artificial intelligence was used as a supporting tool during the development of this project.

Its use focused on:

- **Concept clarification:** Understanding static variables, file descriptors, buffer management, and dynamic memory allocation.
- **Algorithm analysis:** Helping to understand the different stages involved in reading files line by line.
- **Debugging assistance:** Understanding possible errors and memory management problems.
- **Documentation:** Assistance in organizing and writing this README.md file.

AI was used as a complementary learning resource. The implementation, testing, understanding, and final validation of the project were carried out by the author.



# Utilities
makefile:
```makefile
NAME = get_next_line_main

CC = cc
CFLAGS = -g -Wall -Wextra -Werror -D BUFFER_SIZE=1
AR = ar rcs
RM = rm -f

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME):  $(OBJS) 
	$(CC) $(OBJS) -o $(NAME) 

%.o: %.c $(LIBFT_H)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re run
```
main:
```c
#include "get_next_line.h"
#include <fcntl.h>
#include <unistd.h>
int main(void)
{
    char * hola;
    int fd = open("./test.html",O_RDONLY );
    hola=get_next_line(fd);
    printf("phrase:%s",hola);
    free(hola);
    hola=get_next_line(fd);
    printf("phrase:%s",hola);
    free(hola);
    hola=get_next_line(fd);
    printf("phrase:%s",hola);
    free(hola);
    // hola=get_next_line(fd);
    // printf("phrase:%s",hola);
 
    // free(hola);
    return (0);
}
```