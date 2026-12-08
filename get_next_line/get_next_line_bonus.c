/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hrhalmi <hrhalmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 19:05:55 by hrhalmi           #+#    #+#             */
/*   Updated: 2025/12/25 19:39:21 by hrhalmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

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
	static char	*stash[4096];
	char		*new_stash;

	if (fd == -1 || BUFFER_SIZE <= 0)
		return (NULL);
	stash[fd] = ft_fonction(fd, stash[fd]);
	if (!stash[fd] || *stash[fd] == '\0')
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	new_stash = ft_set_up_line(stash[fd]);
	if (!new_stash)
		return (NULL);
	stash[fd] = ft_clean_stash(stash[fd]);
	return (new_stash);
}

/*
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>


int	main(void)
{
	int		fd;
    int		fd2;
	char	*line;
    char	*line2;

	fd = open("file.txt", O_RDONLY);
    fd2 = open("hello.txt", O_RDONLY);
	while (1)
	{
		line = get_next_line(fd);
        line2 = get_next_line(fd2);
		printf("%s\n", line);
        printf("%s\n", line2);
		
        if (!line && !line2)
            break;
        if (line)
            free(line);
        if (line2)
            free(line2);
        }
	close(fd);
    close(fd2);
	return (0);
}
*/
