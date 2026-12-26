#ifndef FT_PRINTF_H
# define FT_PRINTF_H

#  ifndef BUFFER_SIZE
#   define BUFFER_SIZE 42
#  endif
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>
#include <stdio.h>//remove

char * get_next_line(int fd);
char *get_position_return(char * buffer);
int has_read_all_file (size_t bytes_red);
// char * gnl (char * buffer, char * last_char_printed);
void	*ft_memcpy(void *dest, const void *src, size_t n);
void * free_all(char ** first, char ** second);
void * free_one(char ** first);
/**
 * @brief Allocates memory for a character array of size s and assigns it to the pointer c.
 * @param c Pointer to the character array to be allocated.
 * @param s Size of the character array to be allocated.
 * @return Pointer to the allocated memory, or NULL if allocation fails.
 */
void *compact_malloc(char ** c,size_t s);
size_t len(char *str);
#endif