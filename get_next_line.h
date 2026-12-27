/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dockeruser <dockeruser@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:42 by dockeruser        #+#    #+#             */
/*   Updated: 2026/12/27 17:05:21 by dockeruser       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>

char	*get_next_line(int fd);
char	*get_position_return(char *buffer);
int		has_read_all_file(size_t bytes_red);
void	*free_all(char **first, char **second);
void	*free_one(char **first);
/**
 * @brief Allocates a character array of size s and assigns it to c.
 * @param c Pointer to the character array to be allocated.
 * @param s Size of the character array to be allocated.
 * @return Pointer to the allocated memory, or NULL if allocation fails.
 */
void	*compact_malloc(char **c, size_t s);
size_t	len(char *str);
#endif
