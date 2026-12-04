/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reinsert.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/22 15:15:09 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 11:31:01 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "medium_internal.h"
#include "../sort_internal.h"

static void		measure_move(const t_stacks *st, const int *ranks,
					size_t b_depth, t_move *move);
static int		apply_move(t_stacks *st, t_op_log *log,
					const t_move *move);
static void		try_pair(t_move *move, t_rot_pair pair, size_t a_rot,
					size_t b_rot);
static size_t	insert_depth(const int *ranks, size_t n, int rank);

int	medium_reinsert(t_stacks *st, t_op_log *log, int *ranks)
{
	t_move	best;
	t_move	move;
	size_t	b_depth;

	while (st->b.size)
	{
		ps_stack_copy_ranks(&st->a, 0, ranks);
		ps_stack_copy_ranks(&st->b, 0, ranks + st->a.size);
		b_depth = 0;
		while (b_depth < st->b.size)
		{
			measure_move(st, ranks, b_depth, &move);
			if (!b_depth || move.cost < best.cost
				|| (move.cost == best.cost && move.rank < best.rank))
				best = move;
			b_depth++;
		}
		if (apply_move(st, log, &best))
			return (1);
	}
	return (0);
}

static void	measure_move(const t_stacks *st, const int *ranks,
		size_t b_depth, t_move *move)
{
	size_t	ra_n;
	size_t	rra_n;
	size_t	rb_n;
	size_t	rrb_n;
	int		rank;

	rank = ranks[st->a.size + b_depth];
	ra_n = insert_depth(ranks, st->a.size, rank);
	rra_n = (st->a.size - ra_n) % st->a.size;
	rb_n = b_depth;
	rrb_n = (st->b.size - b_depth) % st->b.size;
	move->rank = rank;
	move->pair = RA_RB;
	move->a_rot = ra_n;
	move->b_rot = rb_n;
	move->cost = ra_n;
	if (rb_n > ra_n)
		move->cost = rb_n;
	try_pair(move, RRA_RRB, rra_n, rrb_n);
	try_pair(move, RA_RRB, ra_n, rrb_n);
	try_pair(move, RRA_RB, rra_n, rb_n);
}

static int	apply_move(t_stacks *st, t_op_log *log, const t_move *move)
{
	size_t	shared;

	shared = move->a_rot;
	if (move->b_rot < move->a_rot)
		shared = move->b_rot;
	if (move->pair == RA_RB)
		return (sort_repeat_op(st, log, OP_RR, shared)
			|| sort_repeat_op(st, log, OP_RA, move->a_rot - shared)
			|| sort_repeat_op(st, log, OP_RB, move->b_rot - shared)
			|| ps_op_apply(st, log, OP_PA));
	if (move->pair == RRA_RRB)
		return (sort_repeat_op(st, log, OP_RRR, shared)
			|| sort_repeat_op(st, log, OP_RRA, move->a_rot - shared)
			|| sort_repeat_op(st, log, OP_RRB, move->b_rot - shared)
			|| ps_op_apply(st, log, OP_PA));
	if (move->pair == RA_RRB)
		return (sort_repeat_op(st, log, OP_RA, move->a_rot)
			|| sort_repeat_op(st, log, OP_RRB, move->b_rot)
			|| ps_op_apply(st, log, OP_PA));
	return (sort_repeat_op(st, log, OP_RRA, move->a_rot)
		|| sort_repeat_op(st, log, OP_RB, move->b_rot)
		|| ps_op_apply(st, log, OP_PA));
}

static void	try_pair(t_move *move, t_rot_pair pair, size_t a_rot,
		size_t b_rot)
{
	size_t	cost;

	cost = a_rot + b_rot;
	if (pair == RA_RB || pair == RRA_RRB)
	{
		cost = a_rot;
		if (b_rot > a_rot)
			cost = b_rot;
	}
	if (cost < move->cost)
	{
		move->pair = pair;
		move->a_rot = a_rot;
		move->b_rot = b_rot;
		move->cost = cost;
	}
}

static size_t	insert_depth(const int *ranks, size_t n, int rank)
{
	size_t	i;
	size_t	depth;
	int		target;

	depth = 0;
	target = -1;
	i = 0;
	while (i < n)
	{
		if (ranks[i] > rank && (target < 0 || ranks[i] < target))
		{
			target = ranks[i];
			depth = i;
		}
		i++;
	}
	if (target < 0)
		while (ranks[depth])
			depth++;
	return (depth);
}
