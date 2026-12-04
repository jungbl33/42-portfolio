/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_io.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:45:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <limits.h>
#include <stdbool.h>
#include <unistd.h>

static bool	write_all(int fd, const char *buf, size_t len);

void	ft_putchar_fd(char c, int fd)
{
	write_all(fd, &c, 1);
}

void	ft_putstr_fd(char *s, int fd)
{
	write_all(fd, s, ft_strlen(s));
}

void	ft_putendl_fd(char *s, int fd)
{
	if (write_all(fd, s, ft_strlen(s)))
		write_all(fd, "\n", 1);
}

void	ft_putnbr_fd(int n, int fd)
{
	unsigned int	mag;
	char			buf[32];
	size_t			pos;

	mag = (unsigned int)n;
	if (n < 0)
		mag = 0u - mag;
	pos = sizeof(buf);
	if (mag == 0)
		buf[--pos] = '0';
	while (mag > 0)
	{
		buf[--pos] = (char)('0' + mag % 10);
		mag /= 10;
	}
	if (n < 0)
		buf[--pos] = '-';
	write_all(fd, buf + pos, sizeof(buf) - pos);
}

static bool	write_all(int fd, const char *buf, size_t len)
{
	size_t	chunk;
	ssize_t	written;

	while (len > 0)
	{
		chunk = len;
		if (chunk > INT_MAX)
			chunk = INT_MAX;
		written = write(fd, buf, chunk);
		if (written <= 0)
			return (false);
		buf += written;
		len -= (size_t)written;
	}
	return (true);
}
