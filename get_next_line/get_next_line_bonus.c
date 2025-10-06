/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vdarsuye <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/19 15:48:41 by vdarsuye          #+#    #+#             */
/*   Updated: 2024/10/19 17:38:56 by vdarsuye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*read_buffer(int fd)
{
	char	*buffer;
	ssize_t	bytes_read;

	buffer = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (NULL);
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (bytes_read <= 0)
	{
		free(buffer);
		return (NULL);
	}
	buffer[bytes_read] = '\0';
	return (buffer);
}

char	*store_buffer(int fd, char *stored)
{
	char	*buffer;
	char	*temp;

	while (!stored || !ft_strchr(stored, '\n'))
	{
		buffer = read_buffer(fd);
		if (!buffer)
			return (stored);
		temp = ft_strjoin(stored, buffer);
		free(stored);
		free(buffer);
		stored = temp;
		if (!stored)
			return (NULL);
	}
	return (stored);
}

char	*extract_line(char *stored)
{
	int		i;
	char	*line;

	if (!stored || !stored[0])
		return (NULL);
	i = 0;
	while (stored[i] && stored[i] != '\n')
		i++;
	if (stored[i] == '\n')
		line = ft_substr(stored, 0, i + 1);
	else
		line = ft_substr(stored, 0, i);
	return (line);
}

char	*update_stored(char *stored)
{
	char	*new_stored;
	int		i;

	i = 0;
	while (stored[i] && stored[i] != '\n')
		i++;
	if (!stored[i])
	{
		free(stored);
		return (NULL);
	}
	new_stored = ft_substr(stored, i + 1, ft_strlen(stored) - i - 1);
	free(stored);
	return (new_stored);
}

char	*get_next_line(int fd)
{
	static char	*stored[MAX_FD];
	char		*line;

	if (fd < 0 || fd >= MAX_FD || BUFFER_SIZE <= 0)
		return (NULL);
	stored[fd] = store_buffer(fd, stored[fd]);
	if (!stored[fd])
		return (NULL);
	line = extract_line(stored[fd]);
	stored[fd] = update_stored(stored[fd]);
	return (line);
}
