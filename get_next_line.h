/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akaniber <akaniber@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 16:26:24 by akaniber          #+#    #+#             */
/*   Updated: 2026/01/20 16:26:24 by akaniber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

typedef struct s_line
{
	char	*text;
	char	*before_new_line;
	char	*after_new_line;
}	t_line;

int		index_of(char *text, char character);
char	*concat(char *text1, char *text2, int free1, int free2);
char	*get_next_line(int fd);
int		on_alloc_fail(void *allocate, t_line *line);
t_line	*split_line_parts(t_line *line, int index);

#endif