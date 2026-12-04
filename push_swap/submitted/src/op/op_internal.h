/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_internal.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/14 19:30:11 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/22 10:30:25 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef OP_INTERNAL_H
# define OP_INTERNAL_H
# include "ps_op.h"
# include "ps_stack.h"

/* Descriptor arguments are live and every op argument is valid. */
int			op_log_append(t_op_log *log, t_op op);
const char	*op_text(t_op op);
void		op_mutate(t_stacks *st, t_op op);

#endif
