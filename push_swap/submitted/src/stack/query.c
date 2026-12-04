/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   query.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 15:43:11 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 13:49:11 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stack_internal.h"
#include <stddef.h>

int	ps_stack_rank_at(const t_stack *stack, size_t depth)
{
	const t_node	*node;

	node = stack->top;
	while (depth--)
		node = node->next;
	return (node->rank);
}

void	ps_stack_copy_ranks(const t_stack *stack, size_t start, int *ranks)
{
	const t_node	*node;
	size_t			i;

	node = stack->top;
	i = 0;
	while (i < start)
	{
		node = node->next;
		i++;
	}
	i = 0;
	while (i < stack->size)
	{
		ranks[i] = node->rank;
		node = node->next;
		i++;
	}
}

int	ps_stack_find_rank(const t_stack *stack, int rank, size_t *depth)
{
	const t_node	*node;
	size_t			i;

	*depth = 0;
	node = stack->top;
	i = 0;
	while (i < stack->size)
	{
		if (node->rank == rank)
		{
			*depth = i;
			return (0);
		}
		node = node->next;
		i++;
	}
	return (1);
}

int	ps_stack_is_sorted(const t_stack *stack)
{
	const t_node	*node;
	size_t			i;

	node = stack->top;
	i = 1;
	while (i < stack->size)
	{
		if (node->rank > node->next->rank)
			return (0);
		node = node->next;
		i++;
	}
	return (1);
}

int	ps_stack_is_cyclic_sorted(const t_stack *stack)
{
	const t_node	*node;
	size_t			i;
	int				expected;

	node = stack->top;
	i = 0;
	while (i < stack->size)
	{
		expected = node->rank + 1;
		if ((size_t)expected == stack->size)
			expected = 0;
		if (node->next->rank != expected)
			return (0);
		node = node->next;
		i++;
	}
	return (1);
}
