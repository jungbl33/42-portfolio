/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_io.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_internal.h"
#include <limits.h>
#include <unistd.h>

static bool	write_all(int fd, const unsigned char *data, size_t len);
static bool	flush_and_write(t_writer *w, const char *data, size_t len);

bool	ft_writer_flush(t_writer *w)
{
	bool	ok;

	if (w->buffered == 0)
		return (true);
	ok = write_all(w->fd, w->buf, w->buffered);
	w->buffered = 0;
	return (ok);
}

bool	ft_writer_append(t_writer *w, const char *data, size_t len)
{
	size_t	total;
	size_t	nl;

	total = len;
	if (total > (size_t)(INT_MAX - w->written))
		return (false);
	nl = len;
	while (nl > 0 && data[nl - 1] != '\n')
		nl--;
	if (nl > 0 && !flush_and_write(w, data, nl))
		return (false);
	data += nl;
	len -= nl;
	if (len > sizeof(w->buf) - w->buffered)
	{
		if (!flush_and_write(w, data, len))
			return (false);
	}
	else
	{
		while (len-- > 0)
			w->buf[w->buffered++] = (unsigned char)*data++;
	}
	w->written += (int)total;
	return (true);
}

bool	ft_writer_puts(t_writer *w, const char *s)
{
	size_t	len;

	len = 0;
	while (s[len] != '\0')
		len++;
	return (ft_writer_append(w, s, len));
}

static bool	flush_and_write(t_writer *w, const char *data, size_t len)
{
	if (len <= sizeof(w->buf) - w->buffered)
	{
		while (len-- > 0)
			w->buf[w->buffered++] = (unsigned char)*data++;
		return (ft_writer_flush(w));
	}
	if (!ft_writer_flush(w))
		return (false);
	return (write_all(w->fd, (const unsigned char *)data, len));
}

static bool	write_all(int fd, const unsigned char *data, size_t len)
{
	size_t	chunk;
	ssize_t	n;

	while (len > 0)
	{
		chunk = len;
		if (chunk > INT_MAX)
			chunk = INT_MAX;
		n = write(fd, data, chunk);
		if (n <= 0)
			return (false);
		data += n;
		len -= (size_t)n;
	}
	return (true);
}
