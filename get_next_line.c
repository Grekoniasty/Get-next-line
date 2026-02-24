/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpiasecz <mpiasecz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 11:57:20 by mpiasecz          #+#    #+#             */
/*   Updated: 2025/06/05 13:50:21 by mpiasecz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_free_and_return(char **ptr)
{
	if (ptr && *ptr)
	{
		free(*ptr);
		*ptr = NULL;
	}
	return (NULL);
}

static char	*extract_line(char *saved)
{
	char	*line;
	size_t	len;
	size_t	i;

	if (!saved || !*saved)
		return (NULL);
	len = 0;
	while (saved[len] && saved[len] != '\n')
		len++;
	if (saved[len] == '\n')
		len++;
	line = malloc(sizeof(char) * (len + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = saved[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*update_saved(char *saved)
{
	char	*new_saved;
	size_t	start;
	size_t	len;
	size_t	i;

	if (!saved)
		return (NULL);
	start = 0;
	while (saved[start] && saved[start] != '\n')
		start++;
	if (!saved[start])
		return (ft_free_and_return(&saved));
	start++;
	len = ft_strlen(saved + start);
	if (len == 0)
		return (ft_free_and_return(&saved));
	new_saved = malloc(len + 1);
	if (!new_saved)
		return (ft_free_and_return(&saved));
	i = -1;
	while (++i < len)
		new_saved[i] = saved[start + i];
	new_saved[i] = '\0';
	free(saved);
	return (new_saved);
}

static char	*read_and_save(int fd, char *saved)
{
	char	*buffer;
	int		bytes_read;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (ft_free_and_return(&saved));
	while (!ft_strchr(saved, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free(buffer), ft_free_and_return(&saved));
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		saved = process_buffer(saved, buffer);
		if (!saved)
			return (free(buffer), NULL);
	}
	free(buffer);
	return (saved);
}

char	*get_next_line(int fd)
{
	static char	*saved;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	saved = read_and_save(fd, saved);
	if (!saved)
		return (NULL);
	line = extract_line(saved);
	saved = update_saved(saved);
	return (line);
}
