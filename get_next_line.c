/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/28 17:55:25 by arozados          #+#    #+#             */
/*   Updated: 2026/10/29 16:13:11 by arozados         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
/****
 * @param  the line upto the return
 * @return return the line upto the return
 * 
 */
static char * read_line_up_to_return(int fd)
{
    size_t bytes_readed;
    char * buffer;
    char * line;
    size_t return_index;
    size_t i;

    return_index=-1;
    bytes_readed=read(fd,buffer,BUFFER_SIZE);
    while(bytes_readed != 0){
        bytes_readed=read(fd,buffer,BUFFER_SIZE);
        //TODO:hacer que el buffer detecte si tiene el return 
        //si no despues debes de realizar otra busqueda previamente 
        //antes se a tenido que copiar los valores de buffer en el 
        // linea para buscar un nuevo buffer si se lee y lo encuentra mandarlo al buffer
        //falta or ensar que pasa si encuentra lo siguiente->
        //hola esto es un ejemplo\nhola el buffer al leer hasta aahi leeria mas y ese hola se tiene que guardar en la static
        while(buffer)
        {
            
        }
    }
    return line;
}

char * get_next_line(int fd){
    size_t bytes_readed;
    
    if(BUFFER_SIZE <=0 || fd <3)
        return NULL;
    char * buffer=(char *)malloc(BUFFER_SIZE);
    if(!buffer)
        return (NULL); 
    bytes_readed=read(fd,buffer,BUFFER_SIZE);
    write(1,buffer,bytes_readed);
    while(!get_position_return(buffer) && has_read_all_file(bytes_readed))
    {
        bytes_readed=read(fd,buffer,BUFFER_SIZE);
        write(1,buffer,bytes_readed);            
    }
    
    free(buffer);
    buffer=NULL;
    return buffer;
}
