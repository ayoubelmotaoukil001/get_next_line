/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mota <ael-mota@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 05:24:25 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/28 02:08:00 by ael-mota         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*read_and_stash(int fd, char *stash)
{
	char	*buff;
	ssize_t	bytes_read;

	if (ft_strchr(stash, '\n'))
		return (stash);
	buff = malloc(sizeof(char) * ((size_t)BUFFER_SIZE + 1));
	if (!buff)
		return (free(stash), NULL);
	bytes_read = 1;
	buff[0] = '\0';
	while (bytes_read != 0 && !ft_strchr(buff, '\n'))
	{
		bytes_read = read(fd, buff, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free(buff), free(stash), NULL);
		if (bytes_read > 0)
		{
			buff[bytes_read] = '\0';
			stash = ft_strjoin(stash, buff);
			if (!stash)
				return (free(buff), NULL);
		}
	}
	return (free(buff), stash);
}

char	*extract_line(char *stash)
{
	char	*exline;
	int		c;
	int		i;

	if (!stash || !stash[0])
		return (NULL);
	c = 0;
	while (stash[c] != '\0' && stash[c] != '\n')
		c++;
	if (stash[c] == '\n')
		c++;
	exline = malloc(sizeof(char) * (c + 1));
	if (!exline)
		return (NULL);
	i = 0;
	while (stash[i] != '\0' && stash[i] != '\n')
	{
		exline[i] = stash[i];
		i++;
	}
	if (stash[i] == '\n')
		exline[i++] = '\n';
	exline[i] = '\0';
	return (exline);
}

char	*clean_stash(char *stash)
{
	int		c;
	int		i;
	char	*res;

	if (!stash)
		return (NULL);
	c = 0;
	while (stash[c] != '\0' && stash[c] != '\n')
		c++;
	if (stash[c] == '\0' || stash[c + 1] == '\0')
	{
		free(stash);
		return (NULL);
	}
	c++;
	res = malloc(sizeof(char) * (ft_strlen(stash) - c + 1));
	if (!res)
		return (free(stash), NULL);
	i = 0;
	while (stash[c] != '\0')
		res[i++] = stash[c++];
	res[i] = '\0';
	free(stash);
	return (res);
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
		return (NULL);
	stash[fd] = read_and_stash(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = extract_line(stash[fd]);
	if (!line)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = clean_stash(stash[fd]);
	return (line);
}
