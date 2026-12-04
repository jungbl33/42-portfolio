/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 15:43:11 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/20 17:24:16 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stack_internal.h"
#include "stack_mutation.h"
#include <stddef.h>

static t_node	*detach_top(t_stack *stack);
static void		attach_top(t_stack *stack, t_node *node);

void	stack_push(t_stacks *st, t_stack_id dst_id)
{
	t_stack	*dst;
	t_stack	*src;
	t_node	*node;

	dst = &st->a;
	src = &st->b;
	if (dst_id == PS_STACK_B)
	{
		dst = &st->b;
		src = &st->a;
	}
	node = detach_top(src);
	if (node)
		attach_top(dst, node);
}

static t_node	*detach_top(t_stack *stack)
{
	t_node	*node;

	if (!stack->size)
		return (NULL);
	node = stack->top;
	if (stack->size == 1)
		stack->top = NULL;
	else
	{
		node->prev->next = node->next;
		node->next->prev = node->prev;
		stack->top = node->next;
	}
	stack->size--;
	return (node);
}

static void	attach_top(t_stack *stack, t_node *node)
{
	if (!stack->size)
	{
		node->next = node;
		node->prev = node;
	}
	else
	{
		node->next = stack->top;
		node->prev = stack->top->prev;
		stack->top->prev->next = node;
		stack->top->prev = node;
	}
	stack->top = node;
	stack->size++;
}
