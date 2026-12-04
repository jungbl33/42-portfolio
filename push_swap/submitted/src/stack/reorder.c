/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reorder.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 15:43:11 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/20 16:43:43 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stack_internal.h"
#include "stack_mutation.h"

void	stack_swap(t_stacks *st, t_stack_id id)
{
	t_stack	*stack;
	int		tmp;

	stack = &st->a;
	if (id == PS_STACK_B)
		stack = &st->b;
	if (stack->size < 2)
		return ;
	tmp = stack->top->rank;
	stack->top->rank = stack->top->next->rank;
	stack->top->next->rank = tmp;
}

void	stack_rotate(t_stacks *st, t_stack_id id)
{
	t_stack	*stack;

	stack = &st->a;
	if (id == PS_STACK_B)
		stack = &st->b;
	if (stack->size > 1)
		stack->top = stack->top->next;
}

void	stack_reverse_rotate(t_stacks *st, t_stack_id id)
{
	t_stack	*stack;

	stack = &st->a;
	if (id == PS_STACK_B)
		stack = &st->b;
	if (stack->size > 1)
		stack->top = stack->top->prev;
}
