/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shi-lai <shi-lai@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 04:25:43 by marvin            #+#    #+#             */
/*   Updated: 2026/12/04 15:55:39 by shi-lai          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

ssize_t	read_fill(int fd, char **buf, char **stash)
{
	ssize_t	bytes_read;
	char	*tmp;

	bytes_read = 0;
	while (!ft_has_new_line(*stash, '\n'))
	{
		bytes_read = read(fd, *buf, BUFFER_SIZE);
		if (bytes_read <= 0)
			return (bytes_read);
		(*buf)[bytes_read] = '\0';
		if (!*stash)
			tmp = ft_strjoin("", *buf);
		else
			tmp = ft_strjoin(*stash, *buf);
		if (!tmp)
		{
			clear_stash(stash, buf);
			return (-1);
		}
		free(*stash);
		*stash = tmp;
	}
	return (bytes_read);
}

char	*extract_line(const char *stash)
{
	ssize_t		size;
	const char	*temp;
	char		*line;
	ssize_t		i;

	if (ft_has_new_line(stash, '\n') == NULL)
		size = ft_strlen(stash);
	else
		size = ft_has_new_line(stash, '\n') - stash + 1;
	temp = stash;
	line = malloc(sizeof(char) * (size + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (*temp && i < size)
	{
		line[i] = *temp;
		temp++;
		i++;
	}
	line[size] = '\0';
	return (line);
}

void	update_stash(char **stash, char **buf)
{
	ssize_t	size;
	char	*tmp;
	char	*line;
	int		i;

	if (ft_has_new_line(*stash, '\n'))
		size = ft_strlen(*stash) - (ft_has_new_line(*stash, '\n') - *stash);
	else
	{
		clear_stash(stash, buf);
		return ;
	}
	tmp = malloc(sizeof(char) * (size));
	line = ft_has_new_line(*stash, '\n');
	line++;
	i = 0;
	while (line[i] != '\0')
	{
		tmp[i] = line[i];
		i++;
	}
	line[size] = '\0';
	free(*stash);
	*stash = tmp;
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = (char *)malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	read_fill(fd, &buffer, &stash);
	if (!stash || !stash[0])
	{
		clear_stash(&stash, &buffer);
		return (NULL);
	}
	line = extract_line(stash);
	update_stash(&stash, &buffer);
	if (!line)
	{
		clear_stash(&stash, &buffer);
		return (NULL);
	}
	else
		clear_stash(NULL, &buffer);
	return (line);
}
