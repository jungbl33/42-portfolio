/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stack.h"
#include "libft.h"
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>

static int	reserve_commands(t_commands *commands);

int	emit_op(t_stacks *stacks, t_commands *commands, t_op op)
{
	if (commands->count == UINT_MAX)
		return (1);
	if (commands->count == commands->capacity && reserve_commands(commands))
		return (1);
	commands->items[commands->count++] = op;
	stacks_apply(stacks, op);
	return (0);
}

int	rotate_to_rank(t_stacks *stacks, t_commands *commands,
		t_stack_id side, int rank)
{
	size_t	count;
	t_op	op;

	count = stack_locate(stacks, side, rank);
	if (count == SIZE_MAX)
		return (1);
	op = OP_RA;
	if (side == STACK_B)
		op = OP_RB;
	if (count > stacks->size[side] - count)
	{
		count = stacks->size[side] - count;
		op = OP_RRA;
		if (side == STACK_B)
			op = OP_RRB;
	}
	while (count--)
		if (emit_op(stacks, commands, op))
			return (1);
	return (0);
}

static int	reserve_commands(t_commands *commands)
{
	size_t	capacity;
	t_op	*items;

	capacity = 64;
	if (commands->capacity > UINT_MAX / 2)
		capacity = UINT_MAX;
	else if (commands->capacity)
		capacity = commands->capacity * 2;
	if (capacity > SIZE_MAX / sizeof(*items))
		return (1);
	items = malloc(capacity * sizeof(*items));
	if (!items)
		return (1);
	if (commands->count)
		ft_memcpy(items, commands->items, commands->count * sizeof(*items));
	free(commands->items);
	commands->items = items;
	commands->capacity = capacity;
	return (0);
}
