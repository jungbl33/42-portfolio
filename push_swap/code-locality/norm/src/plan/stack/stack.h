/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STACK_H
# define STACK_H
# include "operation.h"
# include <stddef.h>

typedef enum e_stack_id
{
	STACK_A = 0,
	STACK_B = 1
}	t_stack_id;

typedef struct s_stacks
{
	int		*cells;
	size_t	capacity;
	size_t	head[2];
	size_t	size[2];
}	t_stacks;

typedef struct s_commands
{
	t_op	*items;
	size_t	count;
	size_t	capacity;
}	t_commands;

int		init_stacks(t_stacks *stacks, const int *ranks, size_t n);
int		stack_at(const t_stacks *stacks, t_stack_id side, size_t depth);
/* Return depth of rank on side, or SIZE_MAX if absent. */
size_t	stack_locate(const t_stacks *stacks, t_stack_id side, int rank);
t_op	op_inverse(t_op op);
void	stacks_apply(t_stacks *stacks, t_op op);
/* Failure leaves both stacks and commands unchanged. */
int		emit_op(t_stacks *stacks, t_commands *commands, t_op op);
int		rotate_to_rank(t_stacks *stacks, t_commands *commands,
			t_stack_id side, int rank);

#endif
