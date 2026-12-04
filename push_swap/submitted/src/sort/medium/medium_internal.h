/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_internal.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/22 15:14:41 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 11:45:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MEDIUM_INTERNAL_H
# define MEDIUM_INTERNAL_H
# include "ps_op.h"
# include "ps_stack.h"

typedef enum e_rot_pair
{
	RA_RB,
	RRA_RRB,
	RA_RRB,
	RRA_RB
}	t_rot_pair;

typedef struct s_move
{
	size_t		a_rot;
	size_t		b_rot;
	size_t		cost;
	int			rank;
	t_rot_pair	pair;
}	t_move;

/* st and log are live; a is nonempty and cyclic-sorted. */
/* ranks has room for all elements; failure may leave a synced prefix. */
int	medium_reinsert(t_stacks *st, t_op_log *log, int *ranks);

#endif
