/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekablan <ekablan@student.42istanbul.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/04 03:27:13 by ekablan           #+#    #+#             */
/*   Updated: 2026/03/04 04:10:41 by ekablan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*free_all(char *remainder, char *buffer)
{
	free(remainder);
	free(buffer);
	return (NULL);
}

char	*extract_line(char *remainder)
{
	int	i;

	if (!remainder || remainder[0] == '\0')
		return (NULL);
	i = 0;
	while (remainder[i] != '\0' && remainder[i] != '\n')
		i++;
	if (remainder[i] == '\n')
		i++;
	return (gnl_substr(remainder, 0, i));
}

char	*update_remainder(char *remainder)
{
	char	*rem;
	int		i;

	if (!remainder)
		return (NULL);
	i = 0;
	while (remainder[i] != '\0' && remainder[i] != '\n')
		i++;
	if (remainder[i] == '\0')
	{
		free(remainder);
		return (NULL);
	}
	rem = gnl_substr(remainder, i + 1, gnl_strlen(remainder) - (i + 1));
	free(remainder);
	return (rem);
}

char	*read_and_store(int fd, char *remainder)
{
	char	*buffer;
	ssize_t	bytes_read;

	buffer = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (free_all(remainder, NULL));
	if (!remainder)
		remainder = gnl_strdup("");
	if (!remainder)
		return (free_all(NULL, buffer));
	bytes_read = 1;
	while (bytes_read > 0 && (!has_newline(remainder, '\n')))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free_all(buffer, remainder));
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		remainder = gnl_strjoin(remainder, buffer);
		if (!remainder)
			return (free_all(NULL, buffer));
	}
	free(buffer);
	return (remainder);
}

char	*get_next_line(int fd)
{
	static char	*remainder[1024];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	remainder[fd] = read_and_store(fd, remainder[fd]);
	if (!remainder[fd])
		return (NULL);
	line = extract_line(remainder[fd]);
	if (!line)
	{
		free(remainder[fd]);
		remainder[fd] = NULL;
		return (NULL);
	}
	remainder[fd] = update_remainder(remainder[fd]);
	return (line);
}
