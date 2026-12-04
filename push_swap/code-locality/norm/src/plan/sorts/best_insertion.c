/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   best_insertion.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "medium_internal.h"
#include <limits.h>
#include <stdint.h>

static t_choice		measure_rank(const t_stacks *stacks, size_t b,
						size_t zero);
static size_t		insertion_depth(const t_stacks *stacks, int rank,
						size_t zero);
static t_insertion	pair_move(const t_stacks *stacks, size_t a,
						size_t b, int direction);
static t_insertion	share_rotations(t_insertion move);

t_insertion	best_insertion(const t_stacks *stacks)
{
	t_choice	best;
	t_choice	choice;
	size_t		b;
	size_t		zero;

	best.cost = SIZE_MAX;
	best.rank = INT_MAX;
	zero = stack_locate(stacks, STACK_A, 0);
	b = 0;
	while (b < stacks->size[STACK_B])
	{
		if (b <= best.cost || stacks->size[STACK_B] - b <= best.cost)
		{
			choice = measure_rank(stacks, b, zero);
			if (choice.cost < best.cost
				|| (choice.cost == best.cost && choice.rank < best.rank))
				best = choice;
		}
		b++;
	}
	return (best.move);
}

static t_choice	measure_rank(const t_stacks *stacks, size_t b, size_t zero)
{
	t_choice	best;
	t_insertion	move;
	size_t		a;
	size_t		cost;
	int			direction;

	best.cost = SIZE_MAX;
	best.rank = stack_at(stacks, STACK_B, b);
	a = insertion_depth(stacks, best.rank, zero);
	direction = 0;
	while (direction < 4)
	{
		move = pair_move(stacks, a, b, direction++);
		cost = move.shared.count + move.a.count + move.b.count;
		if (cost >= best.cost)
			continue ;
		best.move = move;
		best.cost = cost;
	}
	return (best);
}

static size_t	insertion_depth(const t_stacks *stacks, int rank, size_t zero)
{
	size_t	lo;
	size_t	hi;
	size_t	mid;
	size_t	size_a;

	size_a = stacks->size[STACK_A];
	lo = 0;
	hi = size_a;
	while (lo < hi)
	{
		mid = lo + (hi - lo) / 2;
		if (stack_at(stacks, STACK_A,
				zero + mid - size_a * (zero + mid >= size_a)) < rank)
			lo = mid + 1;
		else
			hi = mid;
	}
	if (lo == size_a)
		return (zero);
	return (zero + lo - size_a * (zero + lo >= size_a));
}

/* Direction 0..3 selects (RA,RB), (RRA,RRB), (RA,RRB), or (RRA,RB). */
static t_insertion	pair_move(const t_stacks *stacks, size_t a,
		size_t b, int direction)
{
	t_insertion	move;

	move.a.op = OP_RA;
	move.a.count = a;
	move.b.op = OP_RB;
	move.b.count = b;
	if (direction == 1 || direction == 3)
	{
		move.a.op = OP_RRA;
		move.a.count = 0;
		if (a > 0)
			move.a.count = stacks->size[STACK_A] - a;
	}
	if (direction == 1 || direction == 2)
	{
		move.b.op = OP_RRB;
		move.b.count = 0;
		if (b > 0)
			move.b.count = stacks->size[STACK_B] - b;
	}
	return (share_rotations(move));
}

static t_insertion	share_rotations(t_insertion move)
{
	move.shared.op = OP_RRR;
	move.shared.count = 0;
	if (move.a.op == OP_RA)
		move.shared.op = OP_RR;
	if ((move.a.op == OP_RA && move.b.op == OP_RB)
		|| (move.a.op == OP_RRA && move.b.op == OP_RRB))
	{
		move.shared.count = move.a.count;
		if (move.b.count < move.shared.count)
			move.shared.count = move.b.count;
	}
	move.a.count -= move.shared.count;
	move.b.count -= move.shared.count;
	return (move);
}
