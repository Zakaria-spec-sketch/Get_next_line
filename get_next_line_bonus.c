/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmajdoub <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 21:17:17 by zmajdoub          #+#    #+#             */
/*   Updated: 2025/11/27 22:01:49 by zmajdoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*joining_and_freeing(char *stash, char *buffer)
{
	char	*tmp;

	tmp = g_strjoin(stash, buffer);
	free(stash);
	return (tmp);
}

static char	*reading(int fd, char *stash)
{
	char	*buffer;
	int		byt;

	buffer = malloc ((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	byt = 1;
	while (!g_strchr(stash, '\n') && byt > 0)
	{
		byt = read(fd, buffer, BUFFER_SIZE);
		if (byt < 0)
		{
			free(buffer);
			return (NULL);
		}
		buffer[byt] = '\0';
		stash = joining_and_freeing(stash, buffer);
		if (!stash)
		{
			free(buffer);
			return (NULL);
		}
	}
	free(buffer);
	return (stash);
}

static char	*cpyline(char *stash)
{
	int		i;
	char	*line;

	i = 0;
	if (!stash || !stash[0])
		return (NULL);
	while (stash[i] && stash[i] != '\n')
		i++;
	line = malloc(i + 2);
	if (!line)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

static char	*freeing_stash(char *stash)
{
	int		i;
	int		j;
	char	*new;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i])
	{
		free(stash);
		return (NULL);
	}
	new = malloc(g_strlen(stash) - i + 1);
	if (!new)
	{
		free(stash);
		return (NULL);
	}
	i++;
	j = 0;
	while (stash[i])
		new[j++] = stash[i++];
	new[j] = '\0';
	free(stash);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		if (stash[fd])
			free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = reading(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = cpyline(stash[fd]);
	if (!line)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = freeing_stash(stash[fd]);
	return (line);
}
