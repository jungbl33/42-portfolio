/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_internal.h"
#include <unistd.h>

static bool	run_format(t_writer *w, const char *fmt, va_list *ap);

int	ft_printf(const char *restrict format, ...)
{
	int		count;
	va_list	ap;

	va_start(ap, format);
	count = ft_vdprintf(STDOUT_FILENO, format, ap);
	va_end(ap);
	return (count);
}

int	ft_dprintf(int fd, const char *restrict format, ...)
{
	int		count;
	va_list	ap;

	va_start(ap, format);
	count = ft_vdprintf(fd, format, ap);
	va_end(ap);
	return (count);
}

int	ft_vdprintf(int fd, const char *restrict format, va_list ap)
{
	t_writer	w;
	va_list		args;
	bool		ok;

	if (!format)
		return (-1);
	w.fd = fd;
	w.buffered = 0;
	w.written = 0;
	va_copy(args, ap);
	ok = run_format(&w, format, &args);
	if (ok && !ft_writer_flush(&w))
		ok = false;
	va_end(args);
	if (!ok)
		return (-1);
	return (w.written);
}

static bool	run_format(t_writer *w, const char *fmt, va_list *ap)
{
	const char	*lit;

	while (*fmt != '\0')
	{
		lit = fmt;
		while (*fmt != '\0' && *fmt != '%')
			fmt++;
		if (fmt > lit && !ft_writer_append(w, lit, (size_t)(fmt - lit)))
			return (false);
		if (*fmt == '\0')
			break ;
		if (fmt[1] == '\0' || !ft_printf_spec(w, ap, fmt[1]))
			return (false);
		fmt += 2;
	}
	return (true);
}
