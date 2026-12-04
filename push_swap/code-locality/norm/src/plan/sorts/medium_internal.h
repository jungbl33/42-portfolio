/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_internal.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MEDIUM_INTERNAL_H
# define MEDIUM_INTERNAL_H
# include "../stack/stack.h"

typedef struct s_lis
{
	int		*ranks;
	int		*tails;
	int		*previous;
	size_t	length;
}	t_lis;

typedef struct s_run
{
	t_op	op;
	size_t	count;
}	t_run;

typedef struct s_insertion
{
	t_run	shared;
	t_run	a;
	t_run	b;
}	t_insertion;

typedef struct s_choice
{
	t_insertion	move;
	size_t		cost;
	int			rank;
}	t_choice;

/* Return owned keep flags for size[STACK_A] > 0; guarantees keep[0] == 1. */
char		*find_backbone(const t_stacks *stacks);
/* Require sorted ring containing rank 0 in A and non-empty B. */
t_insertion	best_insertion(const t_stacks *stacks);

#endif
