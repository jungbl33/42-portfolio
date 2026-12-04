/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:45:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sorts.h"
#include "complex_internal.h"
#include <stdint.h>
#include <stdlib.h>

static t_encoding	choose_encoding(size_t n);
static t_encoding	finish_encoding(t_trials *work, int failed);
static int			try_base(t_trials *work, size_t n, int base);
static void			init_trial(t_stacks *trial, t_trials *work, size_t n);

int	sort_complex(t_stacks *stacks, t_commands *commands)
{
	t_encoding	encoding;
	int			failed;

	encoding = choose_encoding(stacks->size[STACK_A]);
	if (!encoding.codes)
		return (1);
	failed = radix_run(stacks, commands, encoding, NULL);
	free(encoding.codes);
	return (failed);
}

/* Trial radix_run on 0..n-1 gives permutation P; P[r] maps rank r to r. */
static t_encoding	choose_encoding(size_t n)
{
	t_trials	work;
	int			base;

	work.best_base = 2;
	work.best_count = SIZE_MAX;
	work.best_codes = malloc(n * sizeof(*work.best_codes));
	work.arena = malloc(n * 2 * sizeof(*work.arena));
	if (!work.best_codes || !work.arena)
		return (finish_encoding(&work, 1));
	base = 2;
	while (base <= 11)
		if (try_base(&work, n, base++))
			return (finish_encoding(&work, 1));
	return (finish_encoding(&work, 0));
}

static t_encoding	finish_encoding(t_trials *work, int failed)
{
	t_encoding	result;

	result.codes = work->best_codes;
	result.base = work->best_base;
	if (failed)
	{
		free(work->best_codes);
		result.codes = NULL;
	}
	free(work->arena);
	return (result);
}

static int	try_base(t_trials *work, size_t n, int base)
{
	t_stacks	trial;
	t_encoding	enc;
	size_t		count;
	size_t		i;

	init_trial(&trial, work, n);
	enc.codes = NULL;
	enc.base = base;
	if (radix_run(&trial, NULL, enc, &count))
		return (1);
	if (count >= work->best_count)
		return (0);
	work->best_count = count;
	work->best_base = base;
	i = 0;
	while (i < trial.size[STACK_A])
	{
		work->best_codes[i] = stack_at(&trial, STACK_A, i);
		i++;
	}
	return (0);
}

static void	init_trial(t_stacks *trial, t_trials *work, size_t n)
{
	size_t	i;

	trial->cells = work->arena;
	trial->capacity = n;
	trial->head[STACK_A] = 0;
	trial->head[STACK_B] = 0;
	trial->size[STACK_A] = n;
	trial->size[STACK_B] = 0;
	i = 0;
	while (i < n)
	{
		work->arena[i] = (int)i;
		i++;
	}
}
