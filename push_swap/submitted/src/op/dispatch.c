/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatch.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 15:43:11 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/20 00:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "op_internal.h"
#include "ps_op.h"
#include "../stack/stack_mutation.h"

void	op_mutate(t_stacks *st, t_op op)
{
	if (op == OP_SA || op == OP_SS)
		stack_swap(st, PS_STACK_A);
	if (op == OP_SB || op == OP_SS)
		stack_swap(st, PS_STACK_B);
	if (op == OP_PA)
		stack_push(st, PS_STACK_A);
	if (op == OP_PB)
		stack_push(st, PS_STACK_B);
	if (op == OP_RA || op == OP_RR)
		stack_rotate(st, PS_STACK_A);
	if (op == OP_RB || op == OP_RR)
		stack_rotate(st, PS_STACK_B);
	if (op == OP_RRA || op == OP_RRR)
		stack_reverse_rotate(st, PS_STACK_A);
	if (op == OP_RRB || op == OP_RRR)
		stack_reverse_rotate(st, PS_STACK_B);
}
