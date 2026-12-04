/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sorts.h"
#include "medium_internal.h"
#include <stdlib.h>

static int	move_others(t_stacks *stacks, t_commands *commands,
				const char *keep);
static int	apply_insertion(t_stacks *stacks, t_commands *commands,
				t_insertion move);

int	sort_medium(t_stacks *stacks, t_commands *commands)
{
	char		*keep;
	int			failed;
	t_insertion	move;

	keep = find_backbone(stacks);
	if (!keep)
		return (1);
	failed = move_others(stacks, commands, keep);
	free(keep);
	if (failed)
		return (1);
	while (stacks->size[STACK_B])
	{
		move = best_insertion(stacks);
		if (apply_insertion(stacks, commands, move))
			return (1);
	}
	return (rotate_to_rank(stacks, commands, STACK_A, 0));
}

static int	move_others(t_stacks *stacks, t_commands *commands,
		const char *keep)
{
	size_t	left;
	t_op	op;

	left = stacks->size[STACK_A];
	while (left--)
	{
		op = OP_PB;
		if (keep[stack_at(stacks, STACK_A, 0)])
			op = OP_RA;
		if (emit_op(stacks, commands, op))
			return (1);
	}
	return (0);
}

static int	apply_insertion(t_stacks *stacks, t_commands *commands,
		t_insertion move)
{
	t_run	runs[4];
	size_t	i;
	size_t	j;

	runs[0] = move.shared;
	runs[1] = move.a;
	runs[2] = move.b;
	runs[3].op = OP_PA;
	runs[3].count = 1;
	i = 0;
	while (i < 4)
	{
		j = 0;
		while (j++ < runs[i].count)
			if (emit_op(stacks, commands, runs[i].op))
				return (1);
		i++;
	}
	return (0);
}
