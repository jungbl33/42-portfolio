/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_internal.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 15:23:54 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/20 15:02:55 by sumpark          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SORT_INTERNAL_H
# define SORT_INTERNAL_H
# include <stddef.h>
# include "ps_op.h"
# include "ps_stack.h"

# define SORT_EXACT_LIMIT 5

/* st and log are live; a has at most five dense ranks and b is empty. */
/* Failure may leave a synchronized operation prefix in st and log. */
int		sort_exact(t_stacks *st, t_op_log *log);

/* st and log are live; op is valid. Failure may leave a command prefix. */
int		sort_repeat_op(t_stacks *st, t_op_log *log,
			t_op op, size_t count);
/* st and log are live; id is valid and rank exists; same failure rule. */
int		sort_rotate_to_rank(t_stacks *st, t_op_log *log,
			t_stack_id id, int rank);

#endif
