/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 12:41:06 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/22 20:22:04 by sumpark          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_op.h"
#include "ps_sort.h"
#include "ps_stack.h"
#include "sort_internal.h"

static int	take_low(t_stacks *st, t_op_log *log, int *rank);
static int	take_high(t_stacks *st, t_op_log *log, int *rank);
static int	get_min_dis(const t_stack *stack, int rank, size_t *dis);

int	ps_sort_simple(t_stacks *st, t_op_log *log)
{
	int		low_rank;
	int		high_rank;
	int		max_rank;
	size_t	low_dis;
	size_t	high_dis;

	if (st->a.size <= SORT_EXACT_LIMIT)
		return (sort_exact(st, log));
	if (ps_stack_is_cyclic_sorted(&st->a))
		return (sort_rotate_to_rank(st, log, PS_STACK_A, 0));
	low_rank = 0;
	max_rank = (int)st->a.size - 1;
	high_rank = max_rank;
	while (st->a.size)
		if (get_min_dis(&st->a, low_rank, &low_dis)
			|| get_min_dis(&st->a, high_rank, &high_dis)
			|| (high_dis < low_dis && take_high(st, log, &high_rank))
			|| (high_dis >= low_dis && take_low(st, log, &low_rank)))
			return (1);
	if (sort_rotate_to_rank(st, log, PS_STACK_B, max_rank))
		return (1);
	return (sort_repeat_op(st, log, OP_PA, st->b.size));
}

static int	take_low(t_stacks *st, t_op_log *log, int *rank)
{
	if (sort_rotate_to_rank(st, log, PS_STACK_A, *rank))
		return (1);
	if (ps_op_apply(st, log, OP_PB))
		return (1);
	(*rank)++;
	return (0);
}

static int	take_high(t_stacks *st, t_op_log *log, int *rank)
{
	if (sort_rotate_to_rank(st, log, PS_STACK_A, *rank))
		return (1);
	if (ps_op_apply(st, log, OP_PB))
		return (1);
	if (st->b.size > 1 && ps_op_apply(st, log, OP_RB))
		return (1);
	(*rank)--;
	return (0);
}

static int	get_min_dis(const t_stack *stack, int rank, size_t *dis)
{
	size_t	rev;

	if (ps_stack_find_rank(stack, rank, dis))
		return (1);
	rev = stack->size - *dis;
	if (*dis > rev)
		*dis = rev;
	return (0);
}
