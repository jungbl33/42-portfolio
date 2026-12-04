/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "input_internal.h"
#include <stdlib.h>

static void		init_pairs(t_pair *pairs, const int *values, size_t n);
static t_pair	*merge_sort(t_pair *source, t_pair *target, size_t n);
static void		merge_pass(t_pair *target, const t_pair *source,
					size_t n, size_t width);
static void		merge_runs(t_pair *target, const t_pair *source, t_range range);

int	normalize(int *ranks, size_t n)
{
	t_pair	*pairs;
	t_pair	*sorted;
	size_t	i;

	if (n == 1)
		ranks[0] = 0;
	if (n < 2)
		return (0);
	if (n > SIZE_MAX / sizeof(t_pair) / 2)
		return (1);
	pairs = malloc(n * 2 * sizeof(t_pair));
	if (!pairs)
		return (1);
	init_pairs(pairs, ranks, n);
	sorted = merge_sort(pairs, pairs + n, n);
	i = 0;
	while (i < n)
	{
		if (i > 0 && sorted[i].value == sorted[i - 1].value)
			break ;
		ranks[sorted[i].index] = (int)i;
		i++;
	}
	free(pairs);
	return (i < n);
}

static void	init_pairs(t_pair *pairs, const int *values, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		pairs[i].value = values[i];
		pairs[i].index = i;
		i++;
	}
}

static t_pair	*merge_sort(t_pair *source, t_pair *target, size_t n)
{
	t_pair	*swap;
	size_t	width;

	width = 1;
	while (width < n)
	{
		merge_pass(target, source, n, width);
		swap = source;
		source = target;
		target = swap;
		if (width > n / 2)
			width = n;
		else
			width *= 2;
	}
	return (source);
}

static void	merge_pass(t_pair *target, const t_pair *source,
		size_t n, size_t width)
{
	t_range	range;

	range.left = 0;
	while (range.left < n)
	{
		range.middle = range.left + width;
		if (range.middle > n)
			range.middle = n;
		range.end = range.middle + width;
		if (range.end > n)
			range.end = n;
		merge_runs(target, source, range);
		range.left = range.end;
	}
}

static void	merge_runs(t_pair *target, const t_pair *source, t_range range)
{
	size_t	left;
	size_t	right;
	size_t	out;

	left = range.left;
	right = range.middle;
	out = range.left;
	while (left < range.middle && right < range.end)
	{
		if (source[left].value <= source[right].value)
			target[out++] = source[left++];
		else
			target[out++] = source[right++];
	}
	while (left < range.middle)
		target[out++] = source[left++];
	while (right < range.end)
		target[out++] = source[right++];
}
