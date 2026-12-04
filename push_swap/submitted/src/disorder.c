/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/14 18:38:35 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/24 18:28:07 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ftstdlib.h"
#include "ps_disorder.h"
#include <stdint.h>
#include <stdlib.h>

static int			count_pairs(size_t n, uintmax_t *pairs);
static uintmax_t	count_inversions(const int *ranks, size_t n,
						size_t *tree);
static size_t		prefix_sum(const size_t *tree, size_t slot);
static void			record_rank(size_t *tree, size_t n, size_t slot);

int	ps_disorder_measure(const int *ranks, size_t n, t_disorder *result)
{
	size_t		*tree;
	uintmax_t	pairs;

	result->inversions = 0;
	result->pairs = 0;
	if (n < 2)
		return (0);
	if (n == SIZE_MAX || count_pairs(n, &pairs))
		return (1);
	tree = ft_calloc(n + 1, sizeof(*tree));
	if (!tree)
		return (1);
	result->inversions = count_inversions(ranks, n, tree);
	result->pairs = pairs;
	return (free(tree), 0);
}

static int	count_pairs(size_t n, uintmax_t *pairs)
{
	uintmax_t	left;
	uintmax_t	right;

	left = n;
	right = n - 1;
	if (!(left % 2))
		left /= 2;
	else
		right /= 2;
	if (left > UINTMAX_MAX / right)
		return (1);
	*pairs = left * right;
	return (0);
}

static uintmax_t	count_inversions(const int *ranks, size_t n,
		size_t *tree)
{
	uintmax_t	inv;
	size_t		slot;
	size_t		i;

	inv = 0;
	i = 0;
	while (i < n)
	{
		slot = (size_t)ranks[i] + 1;
		inv += (uintmax_t)(i - prefix_sum(tree, slot));
		record_rank(tree, n, slot);
		i++;
	}
	return (inv);
}

static size_t	prefix_sum(const size_t *tree, size_t slot)
{
	size_t	sum;

	sum = 0;
	while (slot)
	{
		sum += tree[slot];
		slot -= slot & -slot;
	}
	return (sum);
}

static void	record_rank(size_t *tree, size_t n, size_t slot)
{
	while (slot <= n)
	{
		tree[slot]++;
		slot += slot & -slot;
	}
}
