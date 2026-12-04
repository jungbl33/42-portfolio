/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:45:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "complex_internal.h"
#include <limits.h>

static int	scan_place(t_stacks *stacks, t_commands *commands, t_radix *key);
static int	scan_pass(t_stacks *stacks, t_commands *commands,
				t_radix *key, int first);
static int	apply_digit(t_stacks *stacks, t_commands *commands,
				t_radix *key, int offset);
static int	radix_step(t_stacks *stacks, t_commands *commands,
				t_radix *key, t_op op);

int	radix_run(t_stacks *stacks, t_commands *commands, t_encoding enc,
		size_t *out_count)
{
	t_radix	state;
	int		n;

	state.codes = enc.codes;
	state.base = enc.base;
	state.place = 1;
	state.src = STACK_A;
	state.count = 0;
	n = (int)stacks->size[STACK_A];
	while (state.place < n)
	{
		if (scan_place(stacks, commands, &state))
			return (1);
		if (state.place > n / state.base)
			break ;
		state.place *= state.base;
	}
	while (state.src == STACK_B && stacks->size[STACK_B])
		if (radix_step(stacks, commands, &state, OP_PA))
			return (1);
	if (out_count)
		*out_count = state.count;
	return (0);
}

static int	scan_place(t_stacks *stacks, t_commands *commands, t_radix *key)
{
	int	first;

	first = 0;
	while (first < key->base)
	{
		if (scan_pass(stacks, commands, key, first))
			return (1);
		first += 2;
	}
	if (key->src == STACK_A)
		key->src = STACK_B;
	else
		key->src = STACK_A;
	return (0);
}

static int	scan_pass(t_stacks *stacks, t_commands *commands,
		t_radix *key, int first)
{
	size_t	left;
	int		val;
	int		digit;

	left = stacks->size[key->src];
	while (left--)
	{
		val = stack_at(stacks, key->src, 0);
		if (key->codes)
			val = key->codes[val];
		digit = (val / key->place) % key->base;
		if (apply_digit(stacks, commands, key, digit - first))
			return (1);
	}
	return (0);
}

static int	apply_digit(t_stacks *stacks, t_commands *commands,
		t_radix *key, int offset)
{
	t_op	push;
	t_op	rot_src;
	t_op	rot_dst;

	push = OP_PB;
	rot_src = OP_RA;
	rot_dst = OP_RB;
	if (key->src == STACK_B)
	{
		push = OP_PA;
		rot_src = OP_RB;
		rot_dst = OP_RA;
	}
	if (offset != 0 && offset != 1)
		return (radix_step(stacks, commands, key, rot_src));
	if (radix_step(stacks, commands, key, push))
		return (1);
	if (offset == 1)
		return (radix_step(stacks, commands, key, rot_dst));
	return (0);
}

static int	radix_step(t_stacks *stacks, t_commands *commands,
		t_radix *key, t_op op)
{
	if (key->count == UINT_MAX)
		return (1);
	key->count++;
	if (!commands)
	{
		stacks_apply(stacks, op);
		return (0);
	}
	return (emit_op(stacks, commands, op));
}
