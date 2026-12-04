/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/22 16:46:17 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 15:16:48 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "complex_internal.h"
#include "../sort_internal.h"

typedef enum e_action
{
	PUSH_TOP,
	PUSH_BOT,
	KEEP_SRC
}	t_action;

static int		scan_pass(t_stacks *st, t_op_log *log, t_stack_id src,
					const t_radix_key *key);
static t_action	digit_action(const t_stack *stack, int first,
					const t_radix_key *key);
static int		apply_action(t_stacks *st, t_op_log *log, t_stack_id src,
					t_action action);
static int		restore_a(t_stacks *st, t_op_log *log, t_stack_id src);

int	complex_radix(t_stacks *st, t_op_log *log, const int *codes,
		int base)
{
	t_radix_key	key;
	t_stack_id	src;
	int			n;

	key.codes = codes;
	key.base = base;
	key.place = 1;
	src = PS_STACK_A;
	n = (int)st->a.size;
	while (key.place < n)
	{
		if (scan_pass(st, log, src, &key))
			return (1);
		if (src == PS_STACK_A)
			src = PS_STACK_B;
		else
			src = PS_STACK_A;
		if (key.place > n / key.base)
			break ;
		key.place *= key.base;
	}
	return (restore_a(st, log, src));
}

static int	scan_pass(t_stacks *st, t_op_log *log, t_stack_id src,
		const t_radix_key *key)
{
	t_stack	*stack;
	size_t	scan;
	size_t	i;
	int		first;

	stack = &st->a;
	if (src == PS_STACK_B)
		stack = &st->b;
	first = 0;
	while (first < key->base)
	{
		scan = stack->size;
		i = scan;
		while (i--)
			if (apply_action(st, log, src, digit_action(stack, first, key)))
				return (1);
		first += 2;
	}
	return (0);
}

static t_action	digit_action(const t_stack *stack, int first,
		const t_radix_key *key)
{
	int	rank;
	int	digit;

	rank = ps_stack_rank_at(stack, 0);
	digit = (key->codes[rank] / key->place) % key->base;
	if (digit == first)
		return (PUSH_TOP);
	if (digit == first + 1)
		return (PUSH_BOT);
	return (KEEP_SRC);
}

static int	apply_action(t_stacks *st, t_op_log *log, t_stack_id src,
		t_action action)
{
	t_op	push;
	t_op	rot_src;
	t_op	rot_dst;

	push = OP_PB;
	rot_src = OP_RA;
	rot_dst = OP_RB;
	if (src == PS_STACK_B)
	{
		push = OP_PA;
		rot_src = OP_RB;
		rot_dst = OP_RA;
	}
	if (action == PUSH_TOP)
		return (ps_op_apply(st, log, push));
	if (action == PUSH_BOT)
		return (ps_op_apply(st, log, push)
			|| ps_op_apply(st, log, rot_dst));
	return (ps_op_apply(st, log, rot_src));
}

static int	restore_a(t_stacks *st, t_op_log *log, t_stack_id src)
{
	if (src == PS_STACK_A)
		return (0);
	return (sort_repeat_op(st, log, OP_PA, st->b.size));
}
