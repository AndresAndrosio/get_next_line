#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
int main(void)
{
    int fd = open("./get_next_line.c",O_RDONLY );
    get_next_line(fd);
    return (0);
}