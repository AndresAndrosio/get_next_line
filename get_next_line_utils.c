# include "get_next_line.h"

char *get_position_return(char * buffer)
{
    
    while(buffer++){
        if(*buffer =='\n'){
            return buffer; 
        }
    }
    return NULL;
}
int has_read_all_file (size_t bytes_red)
{
    return (bytes_red==0);
}

// char * gnl (char * buffer, char * last_char_printed)
// {
//     char * end_at;
    
//     size_t i;
//     if(!buffer)
//         return (NULL);
    
//     while(buffer[i] != last_char_printed && i < BUFFER_SIZE)
//         i++;
//     end_at=buffer[i];
//     return  end_at;
// }
