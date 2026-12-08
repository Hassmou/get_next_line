/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hassmou <hassmou@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 09:26:53 by hrhalmi           #+#    #+#             */
/*   Updated: 2026/12/05 20:45:18 by hassmou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

// fonction qui prepare la nouvelle reserve stach pour nouvelle ligne
static char	*ft_clean_stash(char *stash)
{
	char	*new_stash;
	char	*str;

	str = ft_strchr_new(stash, '\n');
	if (!str)
	{
		free(stash);
		return (NULL);
	}
	str++;
	new_stash = ft_strdup_gnl(str);
	free(stash);
	return (new_stash);
}

// fonction qui prepare la old stash pour la renvoyer
static char	*ft_set_up_line(char *stash)
{
	size_t	count_start;
	size_t	count;
	char	*tmp;
	char	*old_stash;

	tmp = ft_strchr_new(stash, '\n');
	if (tmp != NULL)
	{
		count = ft_strlen_gnl(tmp);
		count_start = (ft_strlen_gnl(stash) - count) + 1;
	}
	else
		count_start = ft_strlen_gnl(stash);
	old_stash = ft_substr_gnl(stash, 0, count_start);
	return (old_stash);
}

// fonction qui alloue et remplit dans la stash
static char	*ft_fill(char *stash, char *buff)
{
	int		size_stash;
	char	*new_stash;

	size_stash = 0;
	if (stash)
	{
		size_stash = ft_strlen_gnl(stash);
	}
	new_stash = malloc(sizeof(char) * (BUFFER_SIZE + size_stash + 1));
	if (!new_stash)
	{
		return (NULL);
	}
	ft_strjoin_gnl(stash, buff, new_stash);
	if (stash)
		free(stash);
	return (new_stash);
}

static char	*ft_fonction(int fd, char *stash)
{
	char	*buff;
	int		bytes_read;

	buff = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buff)
		return (NULL);
	bytes_read = 1;
	while (!ft_strchr_new(stash, '\n') && bytes_read != 0)
	{
		bytes_read = read(fd, buff, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(buff);
			free(stash);
			return (NULL);
		}
		buff[bytes_read] = '\0';
		stash = ft_fill(stash, buff);
	}
	free(buff);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*new_stash;

	if (fd == -1 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = ft_fonction(fd, stash);
	if (!stash || *stash == '\0')
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	new_stash = ft_set_up_line(stash);
	if (!new_stash)
		return (NULL);
	stash = ft_clean_stash(stash);
	return (new_stash);
}

#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	fd = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (line == NULL)
			break ;
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
