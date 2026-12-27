/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dockeruser <dockeruser@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/28 17:55:25 by arozados          #+#    #+#             */
/*   Updated: 2026/12/27 17:21:47 by dockeruser       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*join(const char *left, const char *right)
{
	char	*result;
	size_t	a;
	size_t	b;

	a = len(left);
	b = len(right);
	if (b > SIZE_MAX - a - 1)
		return (NULL);
	result = malloc(a + b + 1);
	if (!result)
		return (NULL);
	result[a + b] = '\0';
	while (b)
	{
		b--;
		result[a + b] = right[b];
	}
	while (a)
	{
		a--;
		result[a] = left[a];
	}
	return (result);
}

static size_t	index_of_return(const char *str)
{
	size_t	index;

	index = 0;
	while (str[index] && str[index] != '\n')
		index++;
	return (index);
}

static char	*save_remainder(int fd, char *line)
{
	size_t	end;
	char	*rest;

	end = index_of_return(line);
	if (line[end] == '\n')
		end++;
	rest = NULL;
	if (line[end])
		rest = join("", line + end);
	if ((line[end] && !rest) || !set_str_for_fd(fd, rest))
	{
		set_str_for_fd(fd, NULL);
		free(rest);
		free(line);
		return (NULL);
	}
	line[end] = '\0';
	return (line);
}

static char	*read_line_up_to_return(int fd, char *line, char *buffer,
		size_t size)
{
	ssize_t	bytes_read;
	char	*joined;

	if (!line || line[index_of_return(line)] == '\n')
		return (line);
	while (line)
	{
		bytes_read = read(fd, buffer, size);
		if (bytes_read == 0)
			return (line);
		joined = NULL;
		if (bytes_read > 0)
		{
			buffer[bytes_read] = '\0';
			joined = join(line, buffer);
		}
		free(line);
		line = joined;
		if (bytes_read > 0 && buffer[index_of_return(buffer)] == '\n')
			return (line);
	}
	return (NULL);
}

char	*get_next_line(int fd)
{
	char	*line;
	char	*buffer;
	size_t	size;

	if (BUFFER_SIZE <= 0 || (uintmax_t)BUFFER_SIZE >= SIZE_MAX || fd < 0)
		return (NULL);
	size = (size_t)BUFFER_SIZE;
	buffer = malloc(size + 1);
	if (!buffer)
		return (NULL);
	line = join("", get_str_from_fd(fd));
	if (!line)
	{
		free(buffer);
		return (NULL);
	}
	line = read_line_up_to_return(fd, line, buffer, size);
	free(buffer);
	if (line && *line)
		return (save_remainder(fd, line));
	free(line);
	set_str_for_fd(fd, NULL);
	return (NULL);
}
