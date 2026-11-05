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
* @return 1 if its a full line,
*
*/
static char *from_buffer_to_line(char *line,char * buffer, ssize_t bytes_read)
{
    char * temp;
    size_t i_line;
    ssize_t i_buffer;

    i_line=0;
    i_buffer=0;
    temp=NULL;
    while(i_buffer<bytes_read)
        {
            temp=line;
            if(!compact_malloc(&line,i_line+1))
                return free_all(&line,&temp);
            line[i_line]=buffer[i_buffer];
            ft_memcpy(line,temp,i_line);
            free_one(&temp);
            if(buffer[i_buffer] =='\n')
                return (line);
            i_buffer++;
            i_line++;
    }        
    return line;
}
/****
 * @param  the line upto the return
 * @return return the line upto the return
 * 
 */
static char * read_line_up_to_return(int fd,char * line, char * buffer)
{
    // char * temp;
    ssize_t bytes_read;
    
    bytes_read=-1;
    // cambiar mbiar esta condicion cuando la variable sea have_return = 1 && bytes_read !=0
    while(bytes_read !=0){
        bytes_read=read(fd,buffer,BUFFER_SIZE);
        if(bytes_read ==-1)
            return free_all(NULL,&line);
            from_buffer_to_line(line,buffer,bytes_read);
    }
    return line;
}

char * get_next_line(int fd){
    char * line;
    char * buffer;
    // static char * to_print
    line=NULL;
    free(line);
    if(BUFFER_SIZE <=0 || fd <1)
        return NULL;
    if (!compact_malloc(&line,1) || !compact_malloc(&buffer,BUFFER_SIZE))
        return (free_all(&line,&buffer));
    return read_line_up_to_return(fd,line,buffer);
    // de lo que retorna hacer split de \n debe retornar lo restante de buffer para hacer la parte de static

}



// // // // // // // /* ************************************************************************** */
// // // // // // // /*                                                                            */
// // // // // // // /*                                                        :::      ::::::::   */
// // // // // // // /*   get_next_line.c                                    :+:      :+:    :+:   */
// // // // // // // /*                                                    +:+ +:+         +:+     */
// // // // // // // /*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
// // // // // // // /*                                                +#+#+#+#+#+   +#+           */
// // // // // // // /*   Created: 2026/10/28 17:55:25 by arozados          #+#    #+#             */
// // // // // // // /*   Updated: 2026/11/05 16:04:36 by arozados         ###   ########.fr       */
// // // // // // // /*                                                                            */
// // // // // // // /* ************************************************************************** */


// // // // // // // #include "get_next_line.h"
// // // // // // // // /**
// // // // // // // // * @return -1 if there is an error, 0 if its NOT the end of the line, 1 if its a full line, 2 if its end of file
// // // // // // // // *
// // // // // // // // */
// // // // // // // static int from_buffer_to_line(char *line,size_t i_line,char * buffer, ssize_t bytes_read)
// // // // // // // {
// // // // // // //     char * temp;
// // // // // // //     ssize_t i_buffer;

// // // // // // //     i_line=i_line;
// // // // // // //     i_buffer=0;
// // // // // // //     temp=NULL;
// // // // // // //     if(bytes_read == 0)
// // // // // // //         return 2;
// // // // // // //     while(i_buffer<bytes_read)
// // // // // // //         {
// // // // // // //             temp=line;
// // // // // // //             if(!compact_malloc(&line,i_line+1))
// // // // // // //                 return free_all(&line,&temp);
// // // // // // //             line[i_line]=buffer[i_buffer];
// // // // // // //             ft_memcpy(line,temp,i_line);
// // // // // // //             free_one(&temp);
// // // // // // //             if(buffer[i_buffer] =='\n')
// // // // // // //                 return (1);
// // // // // // //             i_buffer++;
// // // // // // //             i_line++;
// // // // // // //     }
// // // // // // //     return 0;
// // // // // // // }

// // // // // // // // static int from_buffer_to_line(char *line, size_t i_line,
// // // // // // // //                                char *buffer, ssize_t bytes_read)
// // // // // // // // {
// // // // // // // //     char *temp;
// // // // // // // //     ssize_t i_buffer;

// // // // // // // //     if (bytes_read == 0)
// // // // // // // //     {
// // // // // // // //         from_buffer_to_line(line,i_line,"\0",1);
// // // // // // // //         return 2;
// // // // // // // //     }
// // // // // // // //     i_buffer = 0;
// // // // // // // //     while (i_buffer < bytes_read)
// // // // // // // //     {
// // // // // // // //         temp = line;
// // // // // // // //         if (!compact_malloc(&line, i_line + 1))
// // // // // // // //             return (free_all(&line, &temp),-1);
// // // // // // // //         line[i_line] = buffer[i_buffer];
// // // // // // // //         ft_memcpy(line, temp, i_line);
// // // // // // // //         free_one(&temp);
// // // // // // // //         if (buffer[i_buffer++] == '\n')
// // // // // // // //             return 1;
// // // // // // // //         i_line++;
// // // // // // // //     }
// // // // // // // //     return 0;
// // // // // // // // }

// // // // // // // /****
// // // // // // //  * @param  the line upto the return
// // // // // // //  * @return return the line upto the return
// // // // // // //  * 
// // // // // // //  */
// // // // // // // static char * read_line_up_to_return(int fd,char * line, char * buffer)
// // // // // // // {
// // // // // // //     // char * temp;
// // // // // // //     // ssize_t i_buffer;
// // // // // // //     size_t i_line;
// // // // // // //     ssize_t bytes_read;
    
// // // // // // //     i_line=0;
// // // // // // //     bytes_read=-1;
// // // // // // //     // i_buffer=0;
// // // // // // //     // cambiar mbiar esta condicion cuando la variable sea have_return = 1 && bytes_read !=0
// // // // // // //     while(bytes_read !=0){
// // // // // // //         bytes_read=read(fd,buffer,BUFFER_SIZE);
// // // // // // //         if(bytes_read ==-1)
// // // // // // //             return free_all(NULL,&line);
// // // // // // //         from_buffer_to_line(line,i_line,buffer,bytes_read);
// // // // // // //     }
// // // // // // //     return line;
// // // // // // // }

// // // // // // // char * get_next_line(int fd){
// // // // // // //     char * line;
// // // // // // //     char * buffer;
// // // // // // //     // static char * to_print
// // // // // // //     line=NULL;
// // // // // // //     free(line);
// // // // // // //     if(BUFFER_SIZE <=0 || fd <1)
// // // // // // //         return NULL;
// // // // // // //     if (!compact_malloc(&line,1) || !compact_malloc(&buffer,BUFFER_SIZE))
// // // // // // //         return (free_all(&line,&buffer));
// // // // // // //     read_line_up_to_return(fd,line,buffer);
// // // // // // //     free(buffer);
// // // // // // //     return line;
// // // // // // //     // de lo que retorna hacer split de \n debe retornar lo restante de buffer para hacer la parte de static

// // // // // // // }