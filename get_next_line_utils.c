/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpiasecz <mpiasecz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 11:57:15 by mpiasecz          #+#    #+#             */
/*   Updated: 2025/06/02 13:31:48 by mpiasecz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	len;

	if (!s)
		return (0);
	len = 0;
	while (s[len])
		len++;
	return (len);
}

char	*ft_strchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (NULL);
}

void	*ft_calloc(size_t nmemb, size_t size)
{
	unsigned int	total_size;
	void			*ptr;
	unsigned char	*byte_ptr;
	unsigned int	i;

	if (nmemb != 0 && size != 0 && (nmemb > SIZE_MAX / size))
		return (NULL);
	total_size = nmemb * size;
	ptr = malloc(total_size);
	if (ptr == NULL)
		return (NULL);
	byte_ptr = (unsigned char *)ptr;
	i = 0;
	while (i < total_size)
	{
		byte_ptr[i] = 0;
		i++;
	}
	return (ptr);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	int		i;
	int		d;
	char	*str;

	i = 0;
	d = 0;
	str = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (str == NULL)
		return (NULL);
	str[i] = '\0';
	while (s1[i] != '\0')
	{
		str[i] = s1[i];
		i++;
	}
	while (s2[d] != '\0')
	{
		str[i] = s2[d];
		d++;
		i++;
	}
	str[i] = '\0';
	return (str);
}

char	*process_buffer(char *saved, char *buffer)
{
	char	*temp;

	if (!saved)
		saved = ft_calloc(1, 1);
	if (!saved)
		return (NULL);
	temp = ft_strjoin(saved, buffer);
	if (!temp)
	{
		free(saved);
		return (NULL);
	}
	free(saved);
	return (temp);
}
