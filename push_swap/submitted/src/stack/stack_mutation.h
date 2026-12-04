/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_mutation.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/23 12:17:24 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 12:20:32 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STACK_MUTATION_H
# define STACK_MUTATION_H
# include "ps_stack.h"

/* st is live and ids are valid; unavailable operations are no-ops. */
void	stack_swap(t_stacks *st, t_stack_id id);
void	stack_push(t_stacks *st, t_stack_id dst);
void	stack_rotate(t_stacks *st, t_stack_id id);
void	stack_reverse_rotate(t_stacks *st, t_stack_id id);

#endif
