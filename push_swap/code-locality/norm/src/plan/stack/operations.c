/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stack.h"

static void	swap_side(t_stacks *stacks, t_stack_id side);
static void	rotate_side(t_stacks *stacks, t_stack_id side);
static void	reverse_side(t_stacks *stacks, t_stack_id side);
static void	push_side(t_stacks *stacks, t_stack_id from, t_stack_id to);

void	stacks_apply(t_stacks *stacks, t_op op)
{
	if (op == OP_SA || op == OP_SS)
		swap_side(stacks, STACK_A);
	if (op == OP_SB || op == OP_SS)
		swap_side(stacks, STACK_B);
	if (op == OP_RA || op == OP_RR)
		rotate_side(stacks, STACK_A);
	if (op == OP_RB || op == OP_RR)
		rotate_side(stacks, STACK_B);
	if (op == OP_RRA || op == OP_RRR)
		reverse_side(stacks, STACK_A);
	if (op == OP_RRB || op == OP_RRR)
		reverse_side(stacks, STACK_B);
	if (op == OP_PA)
		push_side(stacks, STACK_B, STACK_A);
	if (op == OP_PB)
		push_side(stacks, STACK_A, STACK_B);
}

static void	swap_side(t_stacks *stacks, t_stack_id side)
{
	int		*items;
	int		rank;
	size_t	next;

	if (stacks->size[side] < 2)
		return ;
	items = stacks->cells + (size_t)side * stacks->capacity;
	next = stacks->head[side] + 1;
	if (next == stacks->capacity)
		next = 0;
	rank = items[stacks->head[side]];
	items[stacks->head[side]] = items[next];
	items[next] = rank;
}

static void	rotate_side(t_stacks *stacks, t_stack_id side)
{
	size_t	end;
	int		*items;

	if (stacks->size[side] < 2)
		return ;
	items = stacks->cells + (size_t)side * stacks->capacity;
	end = stacks->head[side] + stacks->size[side];
	if (end >= stacks->capacity)
		end -= stacks->capacity;
	items[end] = items[stacks->head[side]];
	stacks->head[side]++;
	if (stacks->head[side] == stacks->capacity)
		stacks->head[side] = 0;
}

static void	reverse_side(t_stacks *stacks, t_stack_id side)
{
	int	rank;

	if (stacks->size[side] < 2)
		return ;
	rank = stack_at(stacks, side, stacks->size[side] - 1);
	if (stacks->head[side] == 0)
		stacks->head[side] = stacks->capacity - 1;
	else
		stacks->head[side]--;
	stacks->cells[(size_t)side * stacks->capacity + stacks->head[side]] = rank;
}

static void	push_side(t_stacks *stacks, t_stack_id from, t_stack_id to)
{
	int	rank;

	if (!stacks->size[from])
		return ;
	rank = stack_at(stacks, from, 0);
	stacks->head[from]++;
	if (stacks->head[from] == stacks->capacity)
		stacks->head[from] = 0;
	stacks->size[from]--;
	if (stacks->head[to] == 0)
		stacks->head[to] = stacks->capacity - 1;
	else
		stacks->head[to]--;
	stacks->cells[(size_t)to * stacks->capacity + stacks->head[to]] = rank;
	stacks->size[to]++;
}
