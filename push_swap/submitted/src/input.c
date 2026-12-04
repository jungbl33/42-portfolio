/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 16:59:55 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/17 09:10:10 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ftctype.h"
#include "ps_input.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

static int		count_values(char *const *args, size_t *n);
static int		parse_arg(const char *arg, int *values, size_t *n);
static size_t	next_token_len(const char *arg, size_t *offset);
static int		parse_value(const char *token, size_t len, int *result);

int	ps_input_parse(char *const *args, int **values, size_t *n)
{
	size_t	count;
	size_t	i;

	*values = NULL;
	*n = 0;
	if (count_values(args, &count))
		return (1);
	if (!count)
		return (0);
	if (count > SIZE_MAX / sizeof(**values))
		return (1);
	*values = malloc(count * sizeof(**values));
	if (!*values)
		return (1);
	i = 0;
	while (args[i] && !parse_arg(args[i], *values, n))
		i++;
	if (args[i])
		return (free(*values), *values = NULL, *n = 0, 1);
	return (0);
}

static int	count_values(char *const *args, size_t *n)
{
	size_t	len;
	size_t	offset;
	size_t	i;

	*n = 0;
	i = 0;
	while (args[i])
	{
		offset = 0;
		len = next_token_len(args[i], &offset);
		if (!len)
			return (1);
		while (len)
		{
			if (*n == SIZE_MAX)
				return (1);
			(*n)++;
			offset += len;
			len = next_token_len(args[i], &offset);
		}
		i++;
	}
	return (0);
}

static int	parse_arg(const char *arg, int *values, size_t *n)
{
	size_t	len;
	size_t	offset;
	size_t	i;
	int		value;

	offset = 0;
	len = next_token_len(arg, &offset);
	while (len)
	{
		if (parse_value(arg + offset, len, &value))
			return (1);
		i = 0;
		while (i < *n && values[i] != value)
			i++;
		if (i < *n)
			return (1);
		values[(*n)++] = value;
		offset += len;
		len = next_token_len(arg, &offset);
	}
	return (0);
}

static size_t	next_token_len(const char *arg, size_t *offset)
{
	size_t	len;

	while (arg[*offset] && ft_isspace(arg[*offset]))
		(*offset)++;
	len = 0;
	while (arg[*offset + len] && !ft_isspace(arg[*offset + len]))
		len++;
	return (len);
}

static int	parse_value(const char *token, size_t len, int *result)
{
	int		value;
	int		limit;
	size_t	i;
	int		neg;

	neg = token[0] == '-';
	i = (neg || token[0] == '+');
	if (i == len)
		return (1);
	limit = INT_MIN + !neg;
	value = 0;
	while (i < len)
	{
		if (!ft_isdigit(token[i]) || value < limit / 10
			|| (value == limit / 10
				&& token[i] - '0' > -(limit % 10)))
			return (1);
		value = (value * 10) - (token[i++] - '0');
	}
	if (!neg)
		value = -value;
	*result = value;
	return (0);
}
