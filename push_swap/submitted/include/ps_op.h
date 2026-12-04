/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_op.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/14 19:30:11 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 14:51:16 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PS_OP_H
# define PS_OP_H
# include "ps_stack.h"
# include <stddef.h>

typedef enum e_op
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR
}	t_op;

/* Initialized logs uniquely own items; clients must not copy or edit them. */
typedef struct s_op_log
{
	t_op	*items;
	size_t	count;
	size_t	capacity;
}	t_op_log;

/* log is fresh or destroyed. */
void	ps_op_log_init(t_op_log *log);
/* log is live or empty; destroy leaves it empty. */
void	ps_op_log_destroy(t_op_log *log);
/* st and log are live; op is valid. Storage failure changes neither. */
int		ps_op_apply(t_stacks *st, t_op_log *log,
			t_op op);
/* log is live; failure may leave a command prefix on stdout. */
int		ps_op_log_write(const t_op_log *log);

#endif
