/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaooli2 <joaooli2@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:01:04 by joaooli2          #+#    #+#             */
/*   Updated: 2026/12/09 01:19:07 by joaooli2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_readline(int fd, char *stash)
{
	char	*temp;
	char	*tmp_str;
	int		bytes;

	temp = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!temp)
		return (NULL);
	bytes = 1;
	while (ft_findsep(stash) == 0 && bytes > 0)
	{
		bytes = read(fd, temp, BUFFER_SIZE);
		if (bytes == -1)
		{
			free(temp);
			free(stash);
			return (NULL);
		}
		temp[bytes] = '\0';
		tmp_str = ft_strjoin(stash, temp);
		free(stash);
		stash = tmp_str;
	}
	free(temp);
	return (stash);
}

static char	*ft_oneline(char *line)
{
	int		i;
	char	*oneline;

	i = 0;
	while (line[i] != '\n' && line[i] != '\0')
		i++;
	oneline = ft_substr(line, 0, (i + 1));
	if (!oneline)
		return (NULL);
	return (oneline);
}

static char	*ft_rest(char *stash)
{
	int		i;
	int		len;
	char	*rest;

	i = 0;
	if (!stash)
		return (NULL);
	while (stash[i] != '\n' && stash[i] != '\0')
		i++;
	if (stash[i] == '\n' && stash[i + 1] != '\0')
	{
		len = ft_strlen(stash);
		rest = ft_substr(stash, (i + 1), (len - i - 1));
		free(stash);
		return (rest);
	}
	else
	{
		free(stash);
		return (NULL);
	}
}

char	*get_next_line(int fd)
{
	static char	*stash[FD_MAX];
	char		*line;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	stash[fd] = ft_readline(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	if (stash[fd][0] == '\0')
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	line = ft_oneline(stash[fd]);
	if (!line)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = ft_rest(stash[fd]);
	return (line);
}
/* 
int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free (line);
		line = get_next_line(fd);
	}
}
 */