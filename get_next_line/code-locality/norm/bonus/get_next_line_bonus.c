/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus_internal.h"
#include <stdint.h>
#include <stdlib.h>

static t_cache	*take_cache(t_cache **slot, int fd);

char	*get_next_line(int fd)
{
	static t_cache	*pending;
	t_cache			*cache;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	cache = take_cache(&pending, fd);
	if (!cache)
		return (NULL);
	line = gnl_read_line(cache);
	if (line && cache->cursor < cache->buffered)
	{
		cache->next = pending;
		pending = cache;
	}
	else
		free(cache);
	return (line);
}

/* Detach cache node so this call owns it through read/return. */
static t_cache	*take_cache(t_cache **slot, int fd)
{
	t_cache		*cache;
	uintmax_t	alloc_size;

	while (*slot && (*slot)->fd != fd)
		slot = &(*slot)->next;
	cache = *slot;
	if (cache)
	{
		*slot = cache->next;
		return (cache);
	}
	alloc_size = (uintmax_t)BUFFER_SIZE;
	if (alloc_size > SIZE_MAX - sizeof(*cache))
		return (NULL);
	cache = malloc(sizeof(*cache) + (size_t)alloc_size);
	if (!cache)
		return (NULL);
	cache->fd = fd;
	cache->cursor = 0;
	cache->buffered = 0;
	cache->capacity = (size_t)alloc_size;
	return (cache);
}
