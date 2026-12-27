/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dockeruser <dockeruser@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:42 by dockeruser        #+#    #+#             */
/*   Updated: 2026/12/27 17:18:07 by dockeruser       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	*free_all(char **first, char **second)
{
	if (first != NULL && *first != NULL)
	{
		free(*first);
		*first = NULL;
	}
	if (second != NULL && *second != NULL)
	{
		free(*second);
		*second = NULL;
	}
	return (NULL);
}

void	*free_one(char **first)
{
	if (*first != NULL)
		free(*first);
	*first = NULL;
	return (NULL);
}

void	*compact_malloc(char **c, size_t s)
{
	if (!c)
		return (NULL);
	*c = malloc(sizeof(char) * s);
	if (!*c)
		return (NULL);
	return (*c);
}

size_t	len(char *str)
{
	size_t	char_amount;

	char_amount = 0;
	if (str)
	{
		while (*str)
		{
			str++;
			char_amount++;
		}
	}
	return (char_amount);
}
