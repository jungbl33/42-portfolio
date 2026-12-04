/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/14 18:39:49 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/17 09:11:35 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_rank.h"
#include "rank_internal.h"
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>

static void		init_pairs(t_pair *pairs, const int *values, size_t n);
static t_pair	*merge_sort(t_pair *pairs, t_pair *work, size_t n);
static void		merge_pass(t_pair *dst, const t_pair *src, size_t n,
					size_t width);
static void		merge_runs(t_pair *dst, const t_pair *src, t_run run);

int	ps_rank_normalize(int *values, size_t n)
{
	t_pair	*pairs;
	t_pair	*sorted;
	size_t	i;

	if (n < 2)
	{
		if (n == 1)
			values[0] = 0;
		return (0);
	}
	if (n > (size_t)INT_MAX || n > SIZE_MAX / sizeof(*pairs) / 2)
		return (1);
	pairs = malloc(n * 2 * sizeof(*pairs));
	if (!pairs)
		return (1);
	init_pairs(pairs, values, n);
	sorted = merge_sort(pairs, pairs + n, n);
	i = 0;
	while (i < n)
	{
		values[sorted[i].index] = (int)i;
		i++;
	}
	return (free(pairs), 0);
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

static t_pair	*merge_sort(t_pair *pairs, t_pair *work, size_t n)
{
	t_pair	*src;
	t_pair	*dst;
	t_pair	*tmp;
	size_t	width;

	src = pairs;
	dst = work;
	width = 1;
	while (width < n)
	{
		merge_pass(dst, src, n, width);
		tmp = src;
		src = dst;
		dst = tmp;
		if (width > n / 2)
			width = n;
		else
			width *= 2;
	}
	return (src);
}

static void	merge_pass(t_pair *dst, const t_pair *src, size_t n,
		size_t width)
{
	t_run	run;

	run.left = 0;
	while (run.left < n)
	{
		run.mid = run.left + width;
		if (run.mid > n)
			run.mid = n;
		run.right = run.mid + width;
		if (run.right > n)
			run.right = n;
		merge_runs(dst, src, run);
		run.left = run.right;
	}
}

static void	merge_runs(t_pair *dst, const t_pair *src, t_run run)
{
	size_t	left;
	size_t	right;
	size_t	out;

	left = run.left;
	right = run.mid;
	out = run.left;
	while (left < run.mid && right < run.right)
	{
		if (src[left].value <= src[right].value)
			dst[out++] = src[left++];
		else
			dst[out++] = src[right++];
	}
	while (left < run.mid)
		dst[out++] = src[left++];
	while (right < run.right)
		dst[out++] = src[right++];
}
