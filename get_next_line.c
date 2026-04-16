/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akaniber <akaniber@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 16:26:17 by akaniber          #+#    #+#             */
/*   Updated: 2026/01/20 16:26:17 by akaniber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>
#include <unistd.h>

static t_line	*get_line(t_line *line)
{
	int	index;

	if (!line)
		return (NULL);
	if (line->after_new_line)
	{
		line->text = concat(line->after_new_line, line->text, 1, 1);
		if (on_alloc_fail(line->text, line))
			return (NULL);
		line->after_new_line = NULL;
	}
	if (!line->text)
		return (NULL);
	index = index_of(line->text, '\n');
	return (split_line_parts(line, index));
}

static t_line	*continue_reading(int fd, t_line *line)
{
	char	*temp;
	int		read_length;

	read_length = 1;
	while (!index_of(line->text, '\n') && read_length > 0)
	{
		temp = malloc((BUFFER_SIZE + 1) * sizeof(char));
		if (on_alloc_fail(temp, line))
			return (NULL);
		read_length = read(fd, temp, BUFFER_SIZE);
		if (read_length <= 0)
			free(temp);
		if (read_length == 0)
			return (line);
		if (read_length < 0 && on_alloc_fail(NULL, line))
			return (NULL);
		temp[read_length] = '\0';
		line->text = concat(line->text, temp, 1, 1);
		if (on_alloc_fail(line->text, line))
			return (NULL);
	}
	return (line);
}

static t_line	*read_all(int fd, t_line *line)
{
	int		read_length;

	line->text = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (on_alloc_fail(line->text, line))
		return (NULL);
	read_length = read(fd, line->text, BUFFER_SIZE);
	if (read_length < 0 && on_alloc_fail(NULL, line))
		return (NULL);
	if (read_length == 0)
	{
		free(line->text);
		line->text = NULL;
		return (line);
	}
	line->text[read_length] = '\0';
	return (continue_reading(fd, line));
}

static char	*handle_remaining_data(t_line **line)
{
	char	*result;

	if (!(*line)->text)
	{
		if ((*line)->after_new_line && (*line)->after_new_line[0] != '\0')
		{
			result = (*line)->after_new_line;
			(*line)->after_new_line = NULL;
			on_alloc_fail(NULL, *line);
			*line = NULL;
			return (result);
		}
		on_alloc_fail(NULL, *line);
		*line = NULL;
		return (NULL);
	}
	*line = get_line(*line);
	if (*line && (*line)->before_new_line)
		return ((*line)->before_new_line);
	on_alloc_fail(NULL, *line);
	*line = NULL;
	return (NULL);
}

char	*get_next_line(int fd)
{
	static t_line	*line = NULL;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (line == NULL)
	{
		line = (t_line *)malloc(sizeof(t_line));
		if (on_alloc_fail(line, line))
			return (NULL);
		line->text = NULL;
		line->after_new_line = NULL;
	}
	line->before_new_line = NULL;
	if (line->after_new_line && index_of(line->after_new_line, '\n'))
	{
		line->text = line->after_new_line;
		line->after_new_line = NULL;
		line = get_line(line);
		if (line && line->before_new_line)
			return (line->before_new_line);
	}
	line = read_all(fd, line);
	if (!line)
		return (NULL);
	return (handle_remaining_data(&line));
}
