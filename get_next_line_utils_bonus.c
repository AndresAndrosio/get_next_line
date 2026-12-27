/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dockeruser <dockeruser@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:42 by dockeruser        #+#    #+#             */
/*   Updated: 2026/12/27 17:26:33 by dockeruser       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	***fd_table(void)
{
	static char	**table;

	return (&table);
}

/* A slot equal to the table's address is a hole; only NULL ends the table. */
static char	**table_for_fd(char ***table, uintmax_t fd, int grow)
{
	char	**next;
	size_t	count;
	size_t	i;

	count = 0;
	while (*table && (*table)[count] && count < fd)
		count++;
	if (*table && (*table)[count])
		return (*table);
	if (!grow || fd >= SIZE_MAX / sizeof(*next) - 1)
		return (NULL);
	next = malloc(((size_t)fd + 2) * sizeof(*next));
	if (!next)
		return (NULL);
	i = (size_t)fd + 1;
	next[i] = NULL;
	while (i--)
		next[i] = (char *)next;
	while (count--)
		if ((*table)[count] != (char *)*table)
			next[count] = (*table)[count];
	free(*table);
	*table = next;
	return (next);
}

char	*get_str_from_fd(int fd)
{
	char	**table;

	if (fd < 0)
		return (NULL);
	table = table_for_fd(fd_table(), (uintmax_t)fd, 0);
	if (!table || table[fd] == (char *)table)
		return (NULL);
	return (table[fd]);
}

int	set_str_for_fd(int fd, char *str)
{
	char	**table;
	size_t	i;

	if (fd < 0)
		return (0);
	table = table_for_fd(fd_table(), (uintmax_t)fd, str != NULL);
	if (!table)
		return (!str);
	if (!str)
		str = (char *)table;
	if (table[fd] == str)
		return (1);
	if (table[fd] != (char *)table)
		free(table[fd]);
	table[fd] = str;
	i = 0;
	while (table[i] == (char *)table)
		i++;
	if (!table[i])
	{
		free(table);
		*fd_table() = NULL;
	}
	return (1);
}

size_t	len(const char *str)
{
	size_t	i;

	i = 0;
	while (str && str[i])
		i++;
	return (i);
}
