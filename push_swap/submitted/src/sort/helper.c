/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 14:21:44 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/20 15:02:48 by sumpark          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sort_internal.h"

static int	rotate_shortest(t_stacks *st, t_op_log *log,
				t_stack_id id, size_t depth);
static t_op	rotation_for(t_stack_id id, int rev);

int	sort_rotate_to_rank(t_stacks *st, t_op_log *log,
		t_stack_id id, int rank)
{
	t_stack	*stack;
	size_t	depth;

	if (id == PS_STACK_A)
		stack = &st->a;
	else
		stack = &st->b;
	if (ps_stack_find_rank(stack, rank, &depth))
		return (1);
	return (rotate_shortest(st, log, id, depth));
}

int	sort_repeat_op(t_stacks *st, t_op_log *log, t_op op, size_t count)
{
	while (count--)
	{
		if (ps_op_apply(st, log, op))
			return (1);
	}
	return (0);
}

static int	rotate_shortest(t_stacks *st, t_op_log *log,
		t_stack_id id, size_t depth)
{
	t_stack	*stack;
	int		rev;
	size_t	count;

	if (id == PS_STACK_A)
		stack = &st->a;
	else
		stack = &st->b;
	rev = depth > stack->size - depth;
	if (rev)
		count = stack->size - depth;
	else
		count = depth;
	return (sort_repeat_op(st, log, rotation_for(id, rev), count));
}

static t_op	rotation_for(t_stack_id id, int rev)
{
	if (id == PS_STACK_A)
	{
		if (rev)
			return (OP_RRA);
		return (OP_RA);
	}
	if (rev)
		return (OP_RRB);
	return (OP_RB);
}
