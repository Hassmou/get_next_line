/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hrhalmi <hrhalmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 09:31:26 by hrhalmi           #+#    #+#             */
/*   Updated: 2025/12/19 03:48:59 by hrhalmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

// #include <fcntl.h> pour utiliser open (main)
# include <stddef.h>
// #include <stdio.h>
# include <stdlib.h>
# include <unistd.h> //pour utiliser read

char	*get_next_line(int fd);
char	*ft_substr_gnl(char const *s, unsigned int start, size_t len);
char	*ft_strdup_gnl(const char *s);
size_t	ft_strlen_gnl(const char *s);
char	*ft_strchr_new(const char *s, int c);
void	ft_strjoin_gnl(char *stash, char *buff, char *res);

#endif
