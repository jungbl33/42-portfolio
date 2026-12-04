/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_fmt.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_internal.h"

static bool	emit_signed(t_writer *w, int val);
static bool	emit_uint(t_writer *w, unsigned int val, char spec);
static bool	emit_ptr(t_writer *w, uintptr_t ptr);
static char	*format_uint(uintmax_t val, unsigned int base,
				const char *digits, char *end);

bool	ft_printf_spec(t_writer *w, va_list *ap, char spec)
{
	char		ch;
	const char	*s;

	if (spec == '%')
		return (ft_writer_append(w, "%", 1));
	if (spec == 'c')
	{
		ch = (char)va_arg(*ap, int);
		return (ft_writer_append(w, &ch, 1));
	}
	if (spec == 's')
	{
		s = va_arg(*ap, const char *);
		if (!s)
			return (ft_writer_append(w, "(null)", 6));
		return (ft_writer_puts(w, s));
	}
	if (spec == 'd' || spec == 'i')
		return (emit_signed(w, va_arg(*ap, int)));
	if (spec == 'u' || spec == 'x' || spec == 'X')
		return (emit_uint(w, va_arg(*ap, unsigned int), spec));
	if (spec == 'p')
		return (emit_ptr(w, (uintptr_t)va_arg(*ap, void *)));
	return (false);
}

static bool	emit_signed(t_writer *w, int val)
{
	char		buf[sizeof(uintmax_t) * 3];
	char		*end;
	char		*start;
	uintmax_t	mag;

	end = buf + sizeof(buf);
	mag = (uintmax_t)val;
	if (val < 0)
		mag = 0u - mag;
	start = format_uint(mag, 10, "0123456789", end);
	if (val < 0)
		*--start = '-';
	return (ft_writer_append(w, start, (size_t)(end - start)));
}

static bool	emit_uint(t_writer *w, unsigned int val, char spec)
{
	char	buf[sizeof(uintmax_t) * 3];
	char	*end;
	char	*start;

	end = buf + sizeof(buf);
	if (spec == 'u')
		start = format_uint(val, 10, "0123456789", end);
	else if (spec == 'x')
		start = format_uint(val, 16, "0123456789abcdef", end);
	else
		start = format_uint(val, 16, "0123456789ABCDEF", end);
	return (ft_writer_append(w, start, (size_t)(end - start)));
}

static bool	emit_ptr(t_writer *w, uintptr_t ptr)
{
	char	buf[sizeof(uintmax_t) * 3];
	char	*end;
	char	*start;

	if (ptr == 0)
		return (ft_writer_append(w, "(nil)", 5));
	end = buf + sizeof(buf);
	start = format_uint((uintmax_t)ptr, 16, "0123456789abcdef", end);
	*--start = 'x';
	*--start = '0';
	return (ft_writer_append(w, start, (size_t)(end - start)));
}

static char	*format_uint(uintmax_t val, unsigned int base,
		const char *digits, char *end)
{
	*--end = digits[val % base];
	val /= base;
	while (val > 0)
	{
		*--end = digits[val % base];
		val /= base;
	}
	return (end);
}
