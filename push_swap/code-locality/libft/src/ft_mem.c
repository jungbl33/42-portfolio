/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mem.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 12:15:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/07 12:15:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;
	size_t				i;

	d = dest;
	s = src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dest);
}

void	ft_bzero(void *s, size_t n)
{
	unsigned char	*d;
	size_t			i;

	d = s;
	i = 0;
	while (i < n)
	{
		d[i] = 0;
		i++;
	}
}

void	*ft_calloc(size_t nmemb, size_t size)
{
	size_t	total;
	void	*mem;

	if (size != 0 && nmemb > SIZE_MAX / size)
		return (NULL);
	total = nmemb * size;
	if (total == 0)
		return (malloc(1));
	mem = malloc(total);
	if (!mem)
		return (NULL);
	ft_bzero(mem, total);
	return (mem);
}

ssize_t	ft_putnstr_fd(const void *s, int fd, size_t len)
{
	const unsigned char	*bytes;
	size_t				chunk;
	ssize_t				written;
	ssize_t				total;

	bytes = s;
	total = 0;
	while (len > 0)
	{
		chunk = len;
		if (chunk > INT_MAX)
			chunk = INT_MAX;
		written = write(fd, bytes, chunk);
		if (written <= 0)
			return (-1);
		bytes += written;
		total += written;
		len -= (size_t)written;
	}
	return (total);
}
