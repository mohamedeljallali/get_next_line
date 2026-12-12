/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meljalla <meljalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:36:36 by meljalla          #+#    #+#             */
/*   Updated: 2026/12/12 14:18:13 by meljalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strdup(char *src)
{
	char	*dest;
	int		i;

	if (!src)
		return (NULL);
	dest = malloc(ft_strlen(src) + 1);
	if (!dest)
		return (NULL);
	i = 0;
	while (src[i])
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

char	*ft_strjoin(char *save, char *buffer)
{
	char	*result;
	int		i;
	int		j;

	if (!save)
		return (ft_strdup(buffer));
	result = malloc(ft_strlen(save) + ft_strlen(buffer) + 1);
	if (result)
	{
		i = -1;
		while (save[++i])
			result[i] = save[i];
		j = 0;
		while (buffer[j])
		{
			result[i] = buffer[j];
			i++;
			j++;
		}
		result[i] = '\0';
	}
	free(save);
	return (result);
}

char	*ft_extract_line(char *save, int *i)
{
	char	*line;
	int		index;

	if (!save)
		return (NULL);
	index = 0;
	while (save[index] && save[index] != '\n')
		index++;
	if (save[index] == '\n')
		index++;
	*i = index;
	line = malloc(index + 1);
	if (!line)
		return (NULL);
	index = 0;
	while (save[index] && save[index] != '\n')
	{
		line[index] = save[index];
		index++;
	}
	if (save[index] == '\n')
		line[index++] = '\n';
	line[index] = '\0';
	return (line);
}

char	*ft_extract_left(char *save, int *i)
{
	char	*new_save;
	int		index;

	if (!save)
		return (NULL);
	index = 0;
	while (save[(*i) + index])
		index++;
	new_save = malloc(index + 1);
	if (new_save)
	{
		index = 0;
		while (save[(*i) + index])
		{
			new_save[index] = save[(*i) + index];
			index++;
		}
		new_save[index] = '\0';
	}
	free(save);
	return (new_save);
}
