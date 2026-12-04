/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_internal.h"
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

static t_read_status	ensure_buffered(t_cache *cache, int fd);
static t_step			append_span(t_cache *cache, t_line *line);
static bool				grow_line(t_line *line, size_t needed, bool complete);
static void				copy_bytes(char *dest, const char *src, size_t count);

char	*get_next_line(int fd)
{
	static t_cache	cache;
	t_line			line;
	t_read_status	status;
	t_step			step;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line.bytes = NULL;
	line.length = 0;
	line.capacity = 0;
	status = ensure_buffered(&cache, fd);
	while (status == READ_OK)
	{
		step = append_span(&cache, &line);
		if (step == LINE_READY)
			return (line.bytes);
		if (step == COPY_FAILED)
			break ;
		status = ensure_buffered(&cache, fd);
	}
	if (status == READ_EOF)
		return (line.bytes);
	cache.cursor = cache.buffered;
	free(line.bytes);
	return (NULL);
}

/* Never invoke read() while unread bytes remain in cache. */
static t_read_status	ensure_buffered(t_cache *cache, int fd)
{
	size_t	cap;
	ssize_t	received;

	if (cache->cursor < cache->buffered)
		return (READ_OK);
	cap = sizeof(cache->bytes);
	if (cap > INT_MAX)
		cap = INT_MAX;
	received = read(fd, cache->bytes, cap);
	if (received < 0)
		return (READ_ERR);
	if (received == 0)
		return (READ_EOF);
	cache->cursor = 0;
	cache->buffered = (size_t)received;
	return (READ_OK);
}

static t_step	append_span(t_cache *cache, t_line *line)
{
	size_t	end;
	size_t	span;
	bool	complete;

	end = cache->cursor;
	while (end < cache->buffered && cache->bytes[end] != '\n')
		end++;
	complete = end < cache->buffered;
	if (complete)
		end++;
	span = end - cache->cursor;
	if (span >= SIZE_MAX - line->length
		|| !grow_line(line, line->length + span + 1, complete))
		return (COPY_FAILED);
	copy_bytes(line->bytes + line->length,
		cache->bytes + cache->cursor, span);
	line->length += span;
	line->bytes[line->length] = '\0';
	cache->cursor = end;
	if (complete)
		return (LINE_READY);
	return (NEED_INPUT);
}

static bool	grow_line(t_line *line, size_t needed, bool complete)
{
	char	*grown;

	if (needed <= line->capacity)
		return (true);
	if (!complete && line->capacity <= SIZE_MAX / 2
		&& line->capacity * 2 > needed)
		needed = line->capacity * 2;
	grown = malloc(needed);
	if (!grown)
		return (false);
	copy_bytes(grown, line->bytes, line->length);
	free(line->bytes);
	line->bytes = grown;
	line->capacity = needed;
	return (true);
}

static void	copy_bytes(char *dest, const char *src, size_t count)
{
	size_t	i;

	i = 0;
	while (i < count)
	{
		dest[i] = src[i];
		i++;
	}
}
