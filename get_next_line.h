#ifndef FT_PRINTF_H
# define FT_PRINTF_H

#  ifndef BUFFER_SIZE
#   define BUFFER_SIZE 42
#  endif
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>

void free_all(char * buffer);
char * get_next_line(int fd);
char *get_position_return(char * buffer);
int has_read_all_file (size_t bytes_red);
char * gnl (char * buffer, char * last_char_printed);

#endif