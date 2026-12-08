/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hrhalmi <hrhalmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 19:06:32 by hrhalmi           #+#    #+#             */
/*   Updated: 2025/12/22 19:39:20 by hrhalmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	ft_strjoin_gnl(char *stash, char *buff, char *res)
{
	int	i;
	int	j;

	i = 0;
	if (stash)
	{
		while (stash[i] != '\0')
		{
			res[i] = stash[i];
			i++;
		}
	}
	j = 0;
	while (buff[j] != '\0')
	{
		res[j + i] = buff[j];
		j++;
	}
	res[j + i] = '\0';
}

size_t	ft_strlen_gnl(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i] != '\0')
	{
		i++;
	}
	return (i);
}

char	*ft_strchr_new(const char *s, int c)
{
	const char	*resultat;

	if (!s)
		return (NULL);
	resultat = NULL;
	while (*s != '\0')
	{
		if (*s == c)
		{
			resultat = s;
			break ;
		}
		s++;
	}
	return ((char *)resultat);
}

char	*ft_strdup_gnl(const char *s)
{
	int		i;
	size_t	nbr;
	char	*p;

	i = 0;
	nbr = ft_strlen_gnl(s);
	p = malloc(sizeof(char) * (nbr + 1));
	if (!p)
		return (NULL);
	while (s[i] != '\0')
	{
		p[i] = s[i];
		i++;
	}
	p[i] = '\0';
	return (p);
}

char	*ft_substr_gnl(char const *s, unsigned int start, size_t len)
{
	size_t	i;
	char	*p;

	if (s == NULL)
		return (NULL);
	if (start >= ft_strlen_gnl(s))
	{
		p = malloc(sizeof(char) * 1);
		if (!p)
			return (NULL);
		p[0] = '\0';
		return (p);
	}
	if (len > ft_strlen_gnl(s) - start)
		len = ft_strlen_gnl(s) - start;
	p = malloc(sizeof(char) * (len + 1));
	if (!p)
		return (NULL);
	i = -1;
	while (++i < len)
		p[i] = s[start + i];
	p[i] = '\0';
	return (p);
}
