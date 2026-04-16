/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akaniber <akaniber@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 16:26:29 by akaniber          #+#    #+#             */
/*   Updated: 2026/01/20 16:26:29 by akaniber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>

static char	*substring(char *text, int start, int end)
{
	char	*result;
	int		i;

	i = 0;
	if (!text || start < 0 || end < 0)
		return (NULL);
	result = (char *)malloc(end - start + 1);
	if (!result)
		return (NULL);
	while (start < end && text[start])
	{
		result[i] = text[start];
		start++;
		i++;
	}
	result[i] = '\0';
	return (result);
}

int	index_of(char *text, char character)
{
	int	i;

	i = 0;
	if (!text)
		return (-1);
	while (text[i] && text[i] != character)
		i++;
	if (text[i] == character)
		return (i + 1);
	return (0);
}

int	on_alloc_fail(void *allocate, t_line *line)
{
	if (!allocate && line)
	{
		if (line->before_new_line)
			free(line->before_new_line);
		if (line->after_new_line)
			free(line->after_new_line);
		if (line->text)
			free(line->text);
		free(line);
		line = NULL;
	}
	return (!allocate);
}

char	*concat(char *text1, char *text2, int free1, int free2)
{
	char	*result;
	int		i;
	int		len;

	if (!text1 && !text2)
		return (NULL);
	result = (char *)malloc(index_of(text1, '\0') + index_of(text2, '\0') + 1);
	if (!result)
		return (NULL);
	len = -1;
	while (text1 && text1[++len])
		result[len] = text1[len];
	i = -1;
	while (text2 && text2[++i])
		result[len++] = text2[i];
	result[len] = '\0';
	if (free1 && text1)
		free(text1);
	if (free2 && text2)
		free(text2);
	return (result);
}

t_line	*split_line_parts(t_line *line, int index)
{
	if (!index)
	{
		line->before_new_line = line->text;
		line->after_new_line = NULL;
		line->text = NULL;
		return (line);
	}
	line->before_new_line = substring(line->text, 0, index);
	if (on_alloc_fail(line->before_new_line, line))
		return (NULL);
	line->after_new_line = substring(line->text, index,
			index_of(line->text, '\0'));
	if (on_alloc_fail(line->after_new_line, line))
		return (NULL);
	free(line->text);
	line->text = NULL;
	return (line);
}
