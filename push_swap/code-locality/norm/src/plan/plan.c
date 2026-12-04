/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plan.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "plan.h"
#include "sorts/sorts.h"
#include "stack/stack.h"
#include "libft.h"
#include <stdlib.h>

/* Select Simple (<20%), Medium (<50%), or Complex strategy. */
static t_sort_method	select_method(const t_input *input);
static int				sort_stacks(t_stacks *stacks, t_commands *commands,
							t_sort_method method);
static bool				is_sorted_ring(const t_stacks *stacks);

t_program	build_program(const t_input *input)
{
	t_program	program;
	t_stacks	stacks;
	t_commands	commands;

	ft_bzero(&program, sizeof(program));
	program.method = select_method(input);
	if (!input->count)
	{
		program.ok = true;
		return (program);
	}
	if (init_stacks(&stacks, input->ranks, input->count))
		return (program);
	ft_bzero(&commands, sizeof(commands));
	program.ok = !sort_stacks(&stacks, &commands, program.method);
	free(stacks.cells);
	if (!program.ok)
	{
		free(commands.items);
		return (program);
	}
	program.operations = commands.items;
	program.count = commands.count;
	return (program);
}

/* Select Simple (<20%), Medium (<50%), or Complex strategy. */
static t_sort_method	select_method(const t_input *input)
{
	if (input->requested == REQ_SIMPLE)
		return (METHOD_SIMPLE);
	if (input->requested == REQ_MEDIUM)
		return (METHOD_MEDIUM);
	if (input->requested == REQ_COMPLEX)
		return (METHOD_COMPLEX);
	if (!input->disorder.pairs
		|| input->disorder.inversions <= (input->disorder.pairs - 1) / 5)
		return (METHOD_SIMPLE);
	if (input->disorder.inversions <= (input->disorder.pairs - 1) / 2)
		return (METHOD_MEDIUM);
	return (METHOD_COMPLEX);
}

static int	sort_stacks(t_stacks *stacks, t_commands *commands,
		t_sort_method method)
{
	if (stacks->size[STACK_A] <= SMALL_MAX_N)
		return (sort_small(stacks, commands));
	if (is_sorted_ring(stacks))
		return (rotate_to_rank(stacks, commands, STACK_A, 0));
	if (method == METHOD_SIMPLE)
		return (sort_simple(stacks, commands));
	if (method == METHOD_MEDIUM)
		return (sort_medium(stacks, commands));
	return (sort_complex(stacks, commands));
}

static bool	is_sorted_ring(const t_stacks *stacks)
{
	size_t	i;
	size_t	n;

	n = stacks->size[STACK_A];
	i = 0;
	while (i < n)
	{
		if (stack_at(stacks, STACK_A, (i + 1) % n)
			!= (stack_at(stacks, STACK_A, i) + 1) % (int)n)
			return (false);
		i++;
	}
	return (true);
}
