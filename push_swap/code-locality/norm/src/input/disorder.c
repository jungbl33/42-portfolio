/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "input_internal.h"
#include "libft.h"
#include <stdlib.h>

static int			count_pairs(size_t n, uintmax_t *pairs);
static uintmax_t	count_inversions(const int *ranks, size_t n, size_t *tree);
static size_t		prefix_sum(const size_t *tree, size_t slot);

int	measure_disorder(const int *ranks, size_t count, t_disorder *out)
{
	size_t	*tree;

	if (count < 2)
		return (0);
	if (count == SIZE_MAX || count_pairs(count, &out->pairs))
		return (1);
	tree = ft_calloc(count + 1, sizeof(*tree));
	if (!tree)
		return (1);
	out->inversions = count_inversions(ranks, count, tree);
	free(tree);
	return (0);
}

static int	count_pairs(size_t n, uintmax_t *pairs)
{
	uintmax_t	left;
	uintmax_t	right;

	left = n;
	right = n - 1;
	if (left % 2 == 0)
		left /= 2;
	else
		right /= 2;
	if (left > UINTMAX_MAX / right)
		return (1);
	*pairs = left * right;
	return (0);
}

static uintmax_t	count_inversions(const int *ranks, size_t n, size_t *tree)
{
	uintmax_t	inversions;
	size_t		i;
	size_t		slot;

	inversions = 0;
	i = 0;
	while (i < n)
	{
		slot = (size_t)ranks[i] + 1;
		inversions += i - prefix_sum(tree, slot);
		while (slot <= n)
		{
			tree[slot]++;
			slot += slot & -slot;
		}
		i++;
	}
	return (inversions);
}

static size_t	prefix_sum(const size_t *tree, size_t slot)
{
	size_t	count;

	count = 0;
	while (slot)
	{
		count += tree[slot];
		slot -= slot & -slot;
	}
	return (count);
}
