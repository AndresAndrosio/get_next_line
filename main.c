#include "get_next_line.h"
#include <fcntl.h>
#include <unistd.h>
int main(void)
{
    char * hola;
    int fd = open("./test.html",O_RDONLY );
    hola=get_next_line(fd);
    printf("phrase:%s",hola);
    // hola=get_next_line(fd);
    // printf("phrase:%s",hola);
    // hola=get_next_line(fd);
    // printf("phrase:%c",(char)hola[0]);
    // hola=get_next_line(fd);
    // printf("phrase:%s",hola);
 
    // free(hola);
    return (0);
}