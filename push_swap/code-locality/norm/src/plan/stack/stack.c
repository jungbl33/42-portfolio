/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stack.h"
#include "libft.h"
#include <stdint.h>
#include <stdlib.h>

int	init_stacks(t_stacks *stacks, const int *ranks, size_t n)
{
	if (n > SIZE_MAX / sizeof(int) / 2)
		return (1);
	ft_bzero(stacks, sizeof(*stacks));
	stacks->cells = malloc(n * 2 * sizeof(int));
	if (!stacks->cells)
		return (1);
	stacks->capacity = n;
	stacks->size[STACK_A] = n;
	ft_memcpy(stacks->cells, ranks, n * sizeof(int));
	return (0);
}

int	stack_at(const t_stacks *stacks, t_stack_id side, size_t depth)
{
	size_t	pos;

	pos = stacks->head[side] + depth;
	if (pos >= stacks->capacity)
		pos -= stacks->capacity;
	return (stacks->cells[(size_t)side * stacks->capacity + pos]);
}

size_t	stack_locate(const t_stacks *stacks, t_stack_id side, int rank)
{
	size_t	depth;

	depth = 0;
	while (depth < stacks->size[side])
	{
		if (stack_at(stacks, side, depth) == rank)
			return (depth);
		depth++;
	}
	return (SIZE_MAX);
}

t_op	op_inverse(t_op op)
{
	if (op == OP_PA)
		return (OP_PB);
	if (op == OP_PB)
		return (OP_PA);
	if (op == OP_RA)
		return (OP_RRA);
	if (op == OP_RB)
		return (OP_RRB);
	if (op == OP_RR)
		return (OP_RRR);
	if (op == OP_RRA)
		return (OP_RA);
	if (op == OP_RRB)
		return (OP_RB);
	if (op == OP_RRR)
		return (OP_RR);
	return (op);
}
