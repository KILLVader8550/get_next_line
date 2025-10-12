/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: naratass <naratass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 13:28:30 by naratass          #+#    #+#             */
/*   Updated: 2025/10/12 15:01:59 by naratass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd);
char	*extract_line(char *stash);
char	*update_stash(char *stash);
char	*get_stash(int fd, char *stash);
size_t	get_stash_size(char *stash);

char	*get_next_line(int fd)
{
	static char	*stash[OPEN_MAX];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= OPEN_MAX)
		return (NULL);
	stash[fd] = get_stash(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = extract_line(stash[fd]);
	stash[fd] = update_stash(stash[fd]);
	return (line);
}

char	*extract_line(char *stash)
{
	char	*line;
	size_t	size;

	size = get_stash_size(stash);
	line = (char *) malloc(sizeof(char) * (size + 1));
	if (!line)
		return (NULL);
	ft_memcpy(line, stash, size);
	line[size] = '\0';
	return (line);
}

char	*update_stash(char *stash)
{
	size_t	offset;
	char	*new_stash;

	offset = get_stash_size(stash);
	if (!stash[offset])
	{
		free(stash);
		return (NULL);
	}
	new_stash = ft_strdup(stash + offset);
	free(stash);
	return (new_stash);
}

char	*get_stash(int fd, char *stash)
{
	char	*buf;
	int		bytes;

	buf = (char *) malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buf)
		return (NULL);
	while (!find_newline(stash))
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		buf[bytes] = '\0';
		stash = ft_strjoin(stash, buf);
		if (!stash)
		{
			free(buf);
			return (NULL);
		}
	}
	free(buf);
	return (stash);
}

size_t	get_stash_size(char *stash)
{
	size_t	size;

	size = 0;
	if (!stash)
		return (0);
	while (stash[size] && stash[size] != '\n')
		size++;
	if (stash[size] == '\n')
		size++;
	return (size);
}
