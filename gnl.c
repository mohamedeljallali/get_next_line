/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gnl.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meljalla <meljalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 11:06:35 by meljalla          #+#    #+#             */
/*   Updated: 2026/12/09 21:37:21 by meljalla         ###   ########.fr       */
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


char	*get_next_line(int fd)
{
	char		*buffer;
	static char	*save;
	char		*line;
	ssize_t		size;
	int	j;

	// line = NULL;
	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL); // free all
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL); //free all
	while (!ft_strchr(save, '\n'))
	{
		size = read(fd, buffer, BUFFER_SIZE);
		if (size < 0) //free all
		{
			free(save);
			save = NULL;
			return (NULL);
		}
		if (!size)
			break ;
		buffer[size] = '\0';
		save = ft_strjoin(&save, buffer);
		if (!save)
			return (NULL); //free all
	}
	line = ft_extract_line(save, &j);
	if (!line)
		return (NULL); //free all
	save = ft_extract_left(&save, &j); //free all if save is null
	if (!*save)
	{
		free(save);
		save = NULL;
	}
	return (line);
}
