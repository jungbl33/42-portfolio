/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "input_internal.h"
#include "libft.h"
#include <limits.h>
#include <stdlib.h>

static int			scan_arg(const char *cursor, t_int_vec *vec);
static int			append_int(t_int_vec *vec, int value);
static int			read_integer(const char **cursor, int *value);
static const char	*skip_space(const char *cursor);

int	read_integers(int first, int argc, char **argv, t_int_vec *vec)
{
	while (first < argc)
	{
		if (scan_arg(argv[first], vec))
			return (1);
		first++;
	}
	return (0);
}

static int	scan_arg(const char *cursor, t_int_vec *vec)
{
	int	value;

	cursor = skip_space(cursor);
	if (*cursor == '\0')
		return (1);
	while (*cursor != '\0')
	{
		if (read_integer(&cursor, &value) || append_int(vec, value))
			return (1);
		cursor = skip_space(cursor);
	}
	return (0);
}

static int	append_int(t_int_vec *vec, int value)
{
	size_t	cap;
	int		*grown;

	if (vec->count == (size_t)INT_MAX)
		return (1);
	if (vec->count == vec->capacity)
	{
		cap = 32;
		if (vec->capacity > (size_t)INT_MAX / 2)
			cap = (size_t)INT_MAX;
		else if (vec->capacity > 0)
			cap = vec->capacity * 2;
		if (cap > SIZE_MAX / sizeof(*grown))
			return (1);
		grown = malloc(cap * sizeof(*grown));
		if (!grown)
			return (1);
		if (vec->count > 0)
			ft_memcpy(grown, vec->data, vec->count * sizeof(*grown));
		free(vec->data);
		vec->data = grown;
		vec->capacity = cap;
	}
	vec->data[vec->count++] = value;
	return (0);
}

/* Accumulate negative so INT_MIN validates without signed overflow. */
static int	read_integer(const char **cursor, int *value)
{
	bool	negative;
	int		limit;
	int		number;

	negative = (**cursor == '-');
	if (negative || **cursor == '+')
		(*cursor)++;
	if (!ft_isdigit((unsigned char)**cursor))
		return (1);
	limit = -INT_MAX;
	if (negative)
		limit = INT_MIN;
	number = 0;
	while (**cursor != '\0' && !ft_isspace((unsigned char)**cursor))
	{
		if (!ft_isdigit((unsigned char)**cursor) || number < limit / 10
			|| (number == limit / 10 && **cursor - '0' > -(limit % 10)))
			return (1);
		number = number * 10 - (**cursor - '0');
		(*cursor)++;
	}
	if (!negative)
		number = -number;
	*value = number;
	return (0);
}

static const char	*skip_space(const char *cursor)
{
	while (ft_isspace((unsigned char)*cursor))
		cursor++;
	return (cursor);
}
