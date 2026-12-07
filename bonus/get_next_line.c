/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 19:08:48 by dsaib             #+#    #+#             */
/*   Updated: 2026/11/10 18:29:50 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_read(int fd, char *data)
{
	char	*temp;
	ssize_t	bytes_read;

	temp = malloc ((size_t)BUFFER_SIZE + 1);
	bytes_read = 1;
	if (!temp)
		return (NULL);
	while (!ft_strchr(data, '\n') && bytes_read != 0)
	{
		bytes_read = read(fd, temp, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(temp);
			free(data);
			return (NULL);
		}
		temp[bytes_read] = '\0';
		data = ft_strjoin(data, temp);
		if (!data)
			break ;
	}
	free(temp);
	return (data);
}

char	*ft_get_line(char *data)
{
	int		i;
	char	*line;

	i = 0;
	if (!data || data[0] == '\0')
		return (NULL);
	while (data[i] && data[i] != '\n')
		i++;
	line = malloc(i + 2);
	if (!line)
		return (NULL);
	i = 0;
	while (data[i] && data[i] != '\n')
	{
		line[i] = data[i];
		i++;
	}
	if (data[i] == '\n')
	{
		line[i] = data[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*ft_clean(char *data)
{
	char	*newdata;
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (data && data[i] && data[i] != '\n')
		i++;
	if (!data || !data[i] || !data[i + 1])
	{
		free(data);
		return (NULL);
	}
	newdata = malloc(ft_strlen(data) - i + 1);
	if (!newdata)
	{
		free(data);
		return (NULL);
	}
	i++;
	while (data[i])
		newdata[j++] = data[i++];
	newdata[j] = '\0';
	free(data);
	return (newdata);
}

char	*get_next_line(int fd)
{
	static char	*data;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || (size_t)BUFFER_SIZE > 2147483647)
	{
		free(data);
		data = NULL;
		return (NULL);
	}
	data = ft_read(fd, data);
	if (!data)
		return (NULL);
	line = ft_get_line(data);
	if (!line)
	{
		free(data);
		data = NULL;
		return (NULL);
	}
	data = ft_clean(data);
	return (line);
}
