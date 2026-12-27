/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 20:25:43 by arozados          #+#    #+#             */
/*   Updated: 2026/12/27 20:25:51 by arozados         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
# include <stddef.h>
# include <stdint.h>
# include <stdlib.h>
# include <unistd.h>

char	*get_next_line(int fd);
size_t	len(const char *str);

/* Borrowed until the entry is replaced or cleared; NULL if absent. */
char	*get_str_from_fd(int fd);
/*
 * Returns 1 on success. A non-NULL input must be a heap string not owned
 * by another fd. Success takes ownership and frees any replaced string
 * (setting the same pointer is a no-op). NULL clears without allocating.
 * On failure (0), the table and the caller's ownership are unchanged.
 */
int		set_str_for_fd(int fd, char *str);
#endif
