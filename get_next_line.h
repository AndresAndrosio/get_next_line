/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 20:30:03 by arozados          #+#    #+#             */
/*   Updated: 2026/12/27 20:30:08 by arozados         ###   ########.fr       */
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
