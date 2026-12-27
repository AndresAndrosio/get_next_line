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

 * @return The concatenated string, or NULL on failure.
 */
static char	*join(char **str1, char **str2)
{
	char	*result;
	size_t	index;
	char	*str1_copy;
	char	*str2_copy;

	if (str1 == NULL || str2 == NULL || *str1 == NULL || *str2 == NULL
		|| !compact_malloc(&result, len(*str1) + len(*str2) + 1))
		return (NULL);
	index = 0;
	str1_copy = *str1;
	str2_copy = *str2;
	while (*str1_copy)
	{
		result[index++] = *str1_copy;
		str1_copy++;
	}
	while (*str2_copy)
	{
		result[index++] = *str2_copy;
		str2_copy++;
	}
	free_one(str1);
	result[index] = '\0';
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

void	get_str_after_return(char **line, char **str_after_return)
{
	size_t	index_return;
	size_t	len_after_return_str;
	char	*new_line;

	if (line == NULL || *line == NULL)
		return ;
	index_return = index_of_return(*line) + 1;
	if ((*line)[index_return - 1] == '\0' || (*line)[index_return] == '\0')
		return ;
	len_after_return_str = len(*line) - index_return;
	if (!compact_malloc(&new_line, index_return + 1)
		|| !compact_malloc(str_after_return, len_after_return_str + 1))
	{
		free_all(&new_line, line);
		return ;
	}
	new_line[index_return] = '\0';
	(*str_after_return)[len_after_return_str] = '\0';
	while (len_after_return_str--)
		(*str_after_return)[len_after_return_str] =
			(*line)[len_after_return_str + index_return];
	while (index_return--)
		new_line[index_return] = (*line)[index_return];
	free_one(line);
	*line = new_line;
}

/**
 * @param  the line upto the return
 * @return return the line upto the return
 *
 */
static char	*read_line_up_to_return(int fd, char *line, char *buffer)
{
	ssize_t	bytes_read;
	size_t	buffer_size;
	int		buffer_has_enter;
	char	*joined;

	buffer_has_enter = (line[index_of_return(line)] == '\n');
	buffer_size = 0;
	if (BUFFER_SIZE > 0)
		buffer_size = BUFFER_SIZE;
	bytes_read = -1;
	while (bytes_read != 0 && buffer_has_enter == 0)
	{
		bytes_read = read(fd, buffer, buffer_size);
		if (bytes_read == -1)
			return (free_all(NULL, &line));
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		buffer_has_enter = (buffer[index_of_return(buffer)] == '\n');
		joined = join(&line, &buffer);
		if (!joined)
			return (free_one(&line));
		line = joined;
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*str_after_return;
	char		*line;
	char		*buffer;

	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	if (!compact_malloc(&buffer, (size_t)BUFFER_SIZE + 1))
		return (free_one(&str_after_return));
	line = str_after_return;
	if (!line && !compact_malloc(&line, 1))
		return (free_one(&buffer));
	if (!str_after_return)
		line[0] = '\0';
	str_after_return = NULL;
	line = read_line_up_to_return(fd, line, buffer);
	if (!line || !*line)
		return (free_all(&buffer, &line));
	get_str_after_return(&line, &str_after_return);
	free_one(&buffer);
	return (line);
}
