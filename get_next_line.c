/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/28 17:55:25 by arozados          #+#    #+#             */
/*   Updated: 2026/11/05 16:08:32 by arozados         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "get_next_line.h"
/**
 * Join two strings into a new string and free the first string.
 * @param str1 Pointer to the first string (to be freed).
 * @param str2 Pointer to the second string. (NOT freed)
 * @return Pointer to the newly allocated string containing the concatenation of str1 and str2.
 *         Returns NULL if memory allocation fails or if either str1 or str2 is NULL.
 */
static char * join(char ** str1,char** str2)
{
    char * result;
    size_t index;
    char *str1_copy;
    char *str2_copy;

    if(str1 == NULL || str2 == NULL || *str1 == NULL || *str2 == NULL ||
        !compact_malloc(&result,(len(*str1)*sizeof(char))+(len(*str2)*sizeof(char))+1))
        return NULL;
    (index=0,str1_copy=*str1,str2_copy=*str2);
    while(*str1_copy)
    {
        result[index]=*str1_copy;
        str1_copy++;
        index++;
    }
    while(*str2_copy)
    {
        result[index]=*str2_copy;
        str2_copy++;
        index++;
    }
    free_one(str1);
    result[index]='\0';
    return result;
}

void  get_str_after_return(char ** line,char **str_after_return){
    size_t index_return; 
    size_t  len_after_return_str;
    char * new_line;

    if(line!=NULL && *line != NULL)
    {
        index_return=0;
        while((*line)[index_return]!='\n' && (*line)[index_return]!='\0')
        index_return++;
        if ((*line)[index_return] == '\0' || (*line)[index_return + 1] == '\0')
            return;
        index_return++;
        len_after_return_str=len(*line)-index_return;
        if(!compact_malloc(&new_line,index_return+1) || !compact_malloc(str_after_return,len_after_return_str+1))
        {
            free_all(&new_line, line);
            return;
        }
        new_line[index_return]='\0';
        (*str_after_return)[len_after_return_str]='\0';
        while(len_after_return_str--)
            (*str_after_return)[len_after_return_str]=(*line)[len_after_return_str+index_return];
        while(index_return--)
            new_line[index_return]=(*line)[index_return];
        free_one(line);
        *line=new_line;
    }
}

/**
 * @param  the line upto the return
 * @return return the line upto the return
 *
 */
static char * read_line_up_to_return(int fd,char * line,char* buffer)
{
    ssize_t bytes_read;
    size_t i_buffer;
    int buffer_has_enter;
    char *joined;

    i_buffer=0;
    while(line[i_buffer] && line[i_buffer]!='\n')
        i_buffer++;
    buffer_has_enter=(line[i_buffer]=='\n');
    bytes_read=-1;
    while(bytes_read !=0 && buffer_has_enter == 0){
        bytes_read=read(fd,buffer,BUFFER_SIZE > 0 ? BUFFER_SIZE : 0);
        if(bytes_read ==-1)
            return free_all(NULL,&line);
        if(bytes_read ==0)
            break;
        buffer[bytes_read]='\0';
        i_buffer=0;
        while(buffer[i_buffer] != '\0')
        {
            if(buffer[i_buffer]=='\n')
                buffer_has_enter=1;
            i_buffer++;
        }
        joined=join(&line,&buffer);
        if(!joined)
            return free_one(&line);
        line=joined;
    }
    return line;
}

char * get_next_line(int fd){
    char * line;
    char * buffer;
    static char * str_after_return;
    if(BUFFER_SIZE <=0 || fd <0)
        return NULL;
    if (!compact_malloc(&buffer,(size_t)BUFFER_SIZE+1))
        return free_one(&str_after_return);
    line=str_after_return;
    if (!line && !compact_malloc(&line,1))
        return free_one(&buffer);
    if (!str_after_return)
        line[0]='\0';
    str_after_return=NULL;
    line=read_line_up_to_return(fd,line,buffer);
    if (!line || !*line)
        return free_all(&buffer,&line);
    get_str_after_return(&line,&str_after_return);
    return (free_one(&buffer),line);
    // de lo que retorna hacer split de \n debe retornar lo restante de buffer para hacer la parte de static

}
