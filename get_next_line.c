/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meljalla <meljalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 11:08:04 by meljalla          #+#    #+#             */
/*   Updated: 2026/12/09 21:05:24 by meljalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	ft_strchr(char *s, char c)
{
	int	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
	{
		if (s[i] == c)
			return (1);
		i++;
	}
	return (0);
}

static char	*ft_free(char **save, char *buffer)
{
	free(*save);
	*save = NULL;
	free(buffer);
	return (NULL);
}

static int	ft_help(char **save, char **line, char *buffer)
{
	int	j;

	*line = ft_extract_line(*save, &j);
	if (!*line)
		return (0);
	*save = ft_extract_left(save, &j);
	if (!*save)
		return (0);
	if (!(**save))
	{
		free(*save);
		*save = NULL;
	}
	free(buffer);
	return (1);
}

char	*get_next_line(int fd)
{
	char		*buffer;
	static char	*save;
	char		*line;
	ssize_t		size;

	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (ft_free(&save, buffer));
	while (!ft_strchr(save, '\n'))
	{
		size = read(fd, buffer, BUFFER_SIZE);
		if (size < 0)
			return (ft_free(&save, buffer));
		if (!size)
			break ;
		buffer[size] = '\0';
		save = ft_strjoin(&save, buffer);
		if (!save)
			return (ft_free(&save, buffer));
	}
	if (!ft_help(&save, &line, buffer))
		return (ft_free(&save, buffer));
	return (line);
}
