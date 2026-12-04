/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_sort.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 09:12:48 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 14:56:16 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PS_SORT_H
# define PS_SORT_H
# include "ps_op.h"
# include "ps_stack.h"

/* st and log are live; a has dense ranks and b is empty. */
/* Failure may leave a synchronized operation prefix in both. */
int	ps_sort_simple(t_stacks *st, t_op_log *log);
int	ps_sort_medium(t_stacks *st, t_op_log *log);
int	ps_sort_complex(t_stacks *st, t_op_log *log);

#endif
