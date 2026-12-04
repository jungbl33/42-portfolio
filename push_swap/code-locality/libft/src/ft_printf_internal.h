/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_internal.h                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_INTERNAL_H
# define FT_PRINTF_INTERNAL_H
# include "ft_printf.h"
# include <stdbool.h>
# include <stddef.h>
# include <stdint.h>
# include <stdio.h>

typedef struct s_writer
{
	int				fd;
	unsigned char	buf[BUFSIZ];
	size_t			buffered;
	int				written;
}	t_writer;

bool	ft_writer_flush(t_writer *w);
bool	ft_writer_append(t_writer *w, const char *data, size_t len);
bool	ft_writer_puts(t_writer *w, const char *s);
bool	ft_printf_spec(t_writer *w, va_list *ap, char spec);

#endif
