/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_stack.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/14 19:07:19 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 13:48:10 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PS_STACK_H
# define PS_STACK_H
# include <stddef.h>

struct	s_node;

typedef enum e_stack_id
{
	PS_STACK_A,
	PS_STACK_B
}	t_stack_id;

typedef struct s_stack
{
	struct s_node	*top;
	size_t			size;
}	t_stack;

/* Initialized stacks uniquely own arena; clients must not copy or edit them. */
typedef struct s_stacks
{
	t_stack			a;
	t_stack			b;
	struct s_node	*arena;
}	t_stacks;

/* st is fresh or destroyed; ranks holds n values. Failure leaves st empty. */
int		ps_stacks_init(t_stacks *st, const int *ranks, size_t n);
/* st is live or empty; destroy leaves it empty. */
void	ps_stacks_destroy(t_stacks *st);
/* stack is live and depth is below size. */
int		ps_stack_rank_at(const t_stack *stack, size_t depth);
/* stack is live; start is below size; ranks has room for size integers. */
void	ps_stack_copy_ranks(const t_stack *stack, size_t start, int *ranks);
/* stack is live; depth points to output. Failure stores zero. */
int		ps_stack_find_rank(const t_stack *stack, int rank, size_t *depth);
/* stack is live; empty and single stacks are sorted. */
int		ps_stack_is_sorted(const t_stack *stack);
/* stack is live and dense-ranked; empty and single stacks are true. */
int		ps_stack_is_cyclic_sorted(const t_stack *stack);

#endif
