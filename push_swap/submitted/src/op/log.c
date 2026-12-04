/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 15:43:11 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 14:56:42 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ftcustom.h"
#include "ftstring.h"
#include "op_internal.h"
#include "ps_op.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

#define LOG_INITIAL_CAPACITY 64U

static int	grow_log(t_op_log *log);

void	ps_op_log_init(t_op_log *log)
{
	log->items = NULL;
	log->count = 0;
	log->capacity = 0;
}

void	ps_op_log_destroy(t_op_log *log)
{
	free(log->items);
	log->items = NULL;
	log->count = 0;
	log->capacity = 0;
}

int	op_log_append(t_op_log *log, t_op op)
{
	if (log->count == UINT_MAX
		|| (log->count == log->capacity && grow_log(log)))
		return (1);
	log->items[log->count++] = op;
	return (0);
}

int	ps_op_log_write(const t_op_log *log)
{
	const char	*text;
	size_t		i;

	i = 0;
	while (i < log->count)
	{
		text = op_text(log->items[i]);
		if (ft_putnstr_fd(text, STDOUT_FILENO, ft_strlen(text)) < 0)
			return (1);
		i++;
	}
	return (0);
}

static int	grow_log(t_op_log *log)
{
	t_op		*items;
	uintmax_t	capacity;

	if (!log->capacity)
		capacity = LOG_INITIAL_CAPACITY;
	else if ((uintmax_t)log->capacity > UINT_MAX / 2U)
		capacity = UINT_MAX;
	else
		capacity = (uintmax_t)log->capacity * 2U;
	if (capacity > SIZE_MAX / sizeof(*items))
		return (1);
	items = malloc((size_t)capacity * sizeof(*items));
	if (!items)
		return (1);
	if (log->count)
		ft_memcpy(items, log->items, log->count * sizeof(*items));
	free(log->items);
	log->items = items;
	log->capacity = (size_t)capacity;
	return (0);
}
