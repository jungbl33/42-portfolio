/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sorts.h"
#include <stdbool.h>

static int	take_extreme(t_stacks *stacks, t_commands *commands,
				int *low, int *high);
static bool	closest_high(const t_stacks *stacks, int low_rank, int high_rank);

int	sort_simple(t_stacks *stacks, t_commands *commands)
{
	int	low;
	int	high;
	int	maximum;

	low = 0;
	maximum = (int)stacks->size[STACK_A] - 1;
	high = maximum;
	while (stacks->size[STACK_A])
		if (take_extreme(stacks, commands, &low, &high))
			return (1);
	if (rotate_to_rank(stacks, commands, STACK_B, maximum))
		return (1);
	while (stacks->size[STACK_B])
		if (emit_op(stacks, commands, OP_PA))
			return (1);
	return (0);
}

static int	take_extreme(t_stacks *stacks, t_commands *commands,
		int *low, int *high)
{
	bool	take_high;
	int		rank;

	take_high = closest_high(stacks, *low, *high);
	rank = *low;
	if (take_high)
		rank = *high;
	if (rotate_to_rank(stacks, commands, STACK_A, rank)
		|| emit_op(stacks, commands, OP_PB))
		return (1);
	if (take_high)
	{
		if (stacks->size[STACK_B] > 1 && emit_op(stacks, commands, OP_RB))
			return (1);
		(*high)--;
	}
	else
		(*low)++;
	return (0);
}

static bool	closest_high(const t_stacks *stacks, int low_rank, int high_rank)
{
	size_t	low;
	size_t	high;

	low = stack_locate(stacks, STACK_A, low_rank);
	high = stack_locate(stacks, STACK_A, high_rank);
	if (low > stacks->size[STACK_A] - low)
		low = stacks->size[STACK_A] - low;
	if (high > stacks->size[STACK_A] - high)
		high = stacks->size[STACK_A] - high;
	return (high < low);
}
