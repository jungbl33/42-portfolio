/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/14 19:07:41 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/17 09:11:04 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stack_internal.h"
#include <stdint.h>
#include <stdlib.h>

static void	reset_stacks(t_stacks *st);
static void	build_ring(t_node *arena, const int *ranks, size_t n);

int	ps_stacks_init(t_stacks *st, const int *ranks, size_t n)
{
	reset_stacks(st);
	if (!n)
		return (0);
	if (n > SIZE_MAX / sizeof(*st->arena))
		return (1);
	st->arena = malloc(n * sizeof(*st->arena));
	if (!st->arena)
		return (1);
	build_ring(st->arena, ranks, n);
	st->a.top = st->arena;
	st->a.size = n;
	return (0);
}

void	ps_stacks_destroy(t_stacks *st)
{
	free(st->arena);
	reset_stacks(st);
}

static void	reset_stacks(t_stacks *st)
{
	st->a.top = NULL;
	st->a.size = 0;
	st->b.top = NULL;
	st->b.size = 0;
	st->arena = NULL;
}

static void	build_ring(t_node *arena, const int *ranks, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		arena[i].rank = ranks[i];
		if (!i)
			arena[i].prev = &arena[n - 1];
		else
			arena[i].prev = &arena[i - 1];
		if (i + 1 == n)
			arena[i].next = &arena[0];
		else
			arena[i].next = &arena[i + 1];
		i++;
	}
}
