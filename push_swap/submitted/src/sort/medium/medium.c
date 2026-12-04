/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/22 15:14:23 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 14:57:25 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ftstdlib.h"
#include "medium_internal.h"
#include "ps_sort.h"
#include "../sort_internal.h"
#include <stdint.h>
#include <stdlib.h>

static int		find_keep(const t_stack *stack, char *keep, int *lis_mem,
					size_t n);
static int		extract(t_stacks *st, t_op_log *log,
					const char *keep, size_t n);
static int		build_lis(const int *ranks, int *tails,
					int *prev, size_t n);
static size_t	lower_bound(const int *tails, size_t n, int rank);

int	ps_sort_medium(t_stacks *st, t_op_log *log)
{
	char	*keep;
	int		*lis_mem;
	size_t	n;

	n = st->a.size;
	if (n <= SORT_EXACT_LIMIT)
		return (sort_exact(st, log));
	if (ps_stack_is_cyclic_sorted(&st->a))
		return (sort_rotate_to_rank(st, log, PS_STACK_A, 0));
	if (n > SIZE_MAX / sizeof(*lis_mem) / 3)
		return (1);
	keep = ft_calloc(n, sizeof(*keep));
	lis_mem = malloc(n * 3 * sizeof(*lis_mem));
	if (!keep || !lis_mem || find_keep(&st->a, keep, lis_mem, n)
		|| extract(st, log, keep, n) || medium_reinsert(st, log, lis_mem)
		|| sort_rotate_to_rank(st, log, PS_STACK_A, 0))
		return (free(keep), free(lis_mem), 1);
	return (free(keep), free(lis_mem), 0);
}

static int	find_keep(const t_stack *stack, char *keep, int *lis_mem,
		size_t n)
{
	int		*ranks;
	int		*tails;
	int		*prev;
	size_t	zero;
	int		rank;

	ranks = lis_mem;
	tails = ranks + n;
	prev = tails + n;
	if (ps_stack_find_rank(stack, 0, &zero))
		return (1);
	ps_stack_copy_ranks(stack, zero, ranks);
	rank = build_lis(ranks, tails, prev, n);
	while (rank >= 0)
	{
		keep[rank] = 1;
		rank = prev[rank];
	}
	return (0);
}

static int	extract(t_stacks *st, t_op_log *log,
		const char *keep, size_t n)
{
	t_op	op;
	size_t	i;
	int		rank;

	i = 0;
	while (i < n)
	{
		rank = ps_stack_rank_at(&st->a, 0);
		op = OP_PB;
		if (keep[rank])
			op = OP_RA;
		if (ps_op_apply(st, log, op))
			return (1);
		i++;
	}
	return (0);
}

static int	build_lis(const int *ranks, int *tails, int *prev, size_t n)
{
	size_t	i;
	size_t	len;
	size_t	slot;
	int		rank;

	i = 0;
	len = 0;
	while (i < n)
	{
		rank = ranks[i];
		slot = lower_bound(tails, len, rank);
		prev[rank] = -1;
		if (slot)
			prev[rank] = tails[slot - 1];
		tails[slot] = rank;
		if (slot == len)
			len++;
		i++;
	}
	return (tails[len - 1]);
}

static size_t	lower_bound(const int *tails, size_t n, int rank)
{
	size_t	lo;
	size_t	hi;
	size_t	mid;

	lo = 0;
	hi = n;
	while (lo < hi)
	{
		mid = lo + ((hi - lo) / 2);
		if (tails[mid] < rank)
			lo = mid + 1;
		else
			hi = mid;
	}
	return (lo);
}
