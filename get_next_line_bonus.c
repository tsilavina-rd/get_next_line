/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsilaran <tsilaran@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/06 16:22:44 by tsilaran          #+#    #+#             */
/*   Updated: 2026/03/06 16:38:22 by tsilaran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*get_line(char	**stash)
{
	char	*line;
	char	*tmp;
	char	*pos;

	if (!*stash || **stash == '\0')
	{
		free(*stash);
		*stash = NULL;
		return (NULL);
	}
	tmp = NULL;
	pos = ft_strchr(*stash, '\n');
	if (pos)
	{
		line = ft_substr(*stash, 0, pos - *stash + 1);
		if (*(pos + 1) != '\0')
			tmp = ft_strdup(pos + 1);
	}
	else
		line = ft_strdup(*stash);
	free(*stash);
	*stash = tmp;
	return (line);
}

static char	*read_file(int fd, char *stash)
{
	char	*buff;
	char	*temp;
	int		re;

	buff = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buff)
		return (NULL);
	re = 1;
	while (re > 0 && !ft_strchr(stash, '\n'))
	{
		re = read(fd, buff, BUFFER_SIZE);
		if (re < 0)
		{
			free(stash);
			free(buff);
			return (NULL);
		}
		buff[re] = '\0';
		temp = ft_strjoin(stash, buff);
		free(stash);
		stash = temp;
	}
	free(buff);
	return (stash);
}

static char	*clean_up(char *stash)
{
	if (stash)
	{
		free(stash);
		stash = NULL;
	}
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*stash[1027];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (clean_up(stash[fd]));
	stash[fd] = read_file(fd, stash[fd]);
	line = get_line(&stash[fd]);
	return (line);
}
