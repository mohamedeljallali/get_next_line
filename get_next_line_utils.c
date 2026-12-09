/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meljalla <meljalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 12:18:38 by meljalla          #+#    #+#             */
/*   Updated: 2026/12/09 20:55:04 by meljalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strdup(char *s)
{
	int		i;
	char	*dest;

	dest = malloc(ft_strlen(s) + 1);
	if (!dest)
		return (NULL);
	i = 0;
	while (s[i])
	{
		dest[i] = s[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

char	*ft_strjoin(char **save, char *buffer)
{
	int		i;
	int		j;
	char	*str;

	if (!buffer)
		return (NULL);
	if (!*save)
		return (ft_strdup(buffer));
	str = malloc(ft_strlen(*save) + ft_strlen(buffer) + 1);
	if (!str)
	{
		free(*save);
		return (NULL);
	}
	i = 0;
	j = 0;
	while ((*save)[i])
		str[j++] = (*save)[i++];
	i = 0;
	while (buffer[i])
		str[j++] = buffer[i++];
	str[j] = '\0';
	free(*save);
	*save = NULL;
	return (str);
}

char	*ft_extract_line(char *save, int *j)
{
	int		i;
	char	*line;

	if (!save)
		return (NULL);
	i = 0;
	while (save[i] && save[i] != '\n')
		i++;
	if (save[i] == '\n')
		i++;
	*j = i;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (save[i] && save[i] != '\n')
	{
		line[i] = save[i];
		i++;
	}
	if (save[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

// char	*ft_extract_left(char **save)
// {
// 	int		i;
// 	int		j;
// 	char	*leftover;

// 	j = 0;
// 	if (!*save)
// 		return (NULL);
// 	while ((*save)[j] && (*save)[j] != '\n')
// 		j++;
// 	if ((*save)[j] == '\n')
// 		j++;
// 	i = 0;
// 	while ((*save)[i + j])
// 		i++;
// 	leftover = malloc(i + 1);
// 	if (!leftover)
// 		return (NULL);
// 	i = 0;
// 	while ((*save)[i + j])
// 	{
// 		leftover[i] = (*save)[i + j];
// 		i++;
// 	}
// 	leftover[i] = '\0';
// 	free(*save);
// 	*save = NULL;
// 	return (leftover);
// }

char	*ft_extract_left(char **save, int *j)
{
	int		i;
	char	*leftover;

	if (!*save)
		return (NULL);
	i = 0;
	while ((*save)[i + (*j)])
		i++;
	leftover = malloc(i + 1);
	if (!leftover)
		return (NULL);
	i = 0;
	while ((*save)[i + (*j)])
	{
		leftover[i] = (*save)[i + (*j)];
		i++;
	}
	leftover[i] = '\0';
	free(*save);
	*save = NULL;
	return (leftover);
}
