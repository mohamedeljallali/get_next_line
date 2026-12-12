/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meljalla <meljalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 09:54:39 by meljalla          #+#    #+#             */
/*   Updated: 2026/12/12 17:51:46 by meljalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static int	search_newline(char *s, char c)
{
	if (!s)
		return (0);
	while (*s)
	{
		if (*s == c)
			return (1);
		s++;
	}
	return (0);
}

static int	helper(char **line, char **save, char *buffer)
{
	int	i;

	*line = ft_extract_line(*save, &i);
	if (!*line)
		return (0);
	*save = ft_extract_left(*save, &i);
	if (!*save)
	{
		free(*line);
		return (0);
	}
	if (!**save)
	{
		free(*save);
		*save = NULL;
	}
	free(buffer);
	return (1);
}

static char	*ft_free(char **save, char *buffer)
{
	free(*save);
	*save = NULL;
	free(buffer);
	return (NULL);
}

char	*get_next_line(int fd)
{
	char		*buffer;
	static char	*save[MAX_FD];
	char		*line;
	ssize_t		n_read;

	if (BUFFER_SIZE <= 0 || fd < 0 || fd >= MAX_FD)
		return (NULL);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (ft_free(&save[fd], buffer));
	while (!search_newline(save[fd], '\n'))
	{
		n_read = read(fd, buffer, BUFFER_SIZE);
		if (n_read < 0)
			return (ft_free(&save[fd], buffer));
		if (!n_read)
			break ;
		buffer[n_read] = '\0';
		save[fd] = ft_strjoin(save[fd], buffer);
		if (!save[fd])
			return (ft_free(&save[fd], buffer));
	}
	if (!helper(&line, &save[fd], buffer))
		return (ft_free(&save[fd], buffer));
	return (line);
}
