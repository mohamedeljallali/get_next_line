/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meljalla <meljalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 09:54:39 by meljalla          #+#    #+#             */
/*   Updated: 2026/12/12 17:51:33 by meljalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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
	static char	*save;
	char		*line;
	ssize_t		n_read;

	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (ft_free(&save, buffer));
	while (!search_newline(save, '\n'))
	{
		n_read = read(fd, buffer, BUFFER_SIZE);
		if (n_read < 0)
			return (ft_free(&save, buffer));
		if (!n_read)
			break ;
		buffer[n_read] = '\0';
		save = ft_strjoin(save, buffer);
		if (!save)
			return (ft_free(&save, buffer));
	}
	if (!helper(&line, &save, buffer))
		return (ft_free(&save, buffer));
	return (line);
}
