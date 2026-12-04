/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 15:43:11 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/17 09:09:19 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "op_internal.h"
#include "ps_op.h"

int	ps_op_apply(t_stacks *st, t_op_log *log, t_op op)
{
	if (op_log_append(log, op))
		return (1);
	op_mutate(st, op);
	return (0);
}

const char	*op_text(t_op op)
{
	const char *const	text[] = {
	[OP_SA] = "sa\n", [OP_SB] = "sb\n", [OP_SS] = "ss\n",
	[OP_PA] = "pa\n", [OP_PB] = "pb\n", [OP_RA] = "ra\n",
	[OP_RB] = "rb\n", [OP_RR] = "rr\n", [OP_RRA] = "rra\n",
	[OP_RRB] = "rrb\n", [OP_RRR] = "rrr\n"};

	return (text[op]);
}
