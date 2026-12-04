/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/22 15:17:06 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 14:56:59 by sumpark          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "complex_internal.h"
#include "ftstring.h"
#include "ps_sort.h"
#include "../sort_internal.h"
#include <stdlib.h>

static int	build_codes(int *codes, int *best_base, size_t n);
static int	eval_base(int *codes, size_t n, int base, size_t *count);

int	ps_sort_complex(t_stacks *st, t_op_log *log)
{
	int	*codes;
	int	base;

	if (st->a.size <= SORT_EXACT_LIMIT)
		return (sort_exact(st, log));
	if (ps_stack_is_cyclic_sorted(&st->a))
		return (sort_rotate_to_rank(st, log, PS_STACK_A, 0));
	codes = malloc(st->a.size * sizeof(*codes));
	if (!codes)
		return (1);
	if (build_codes(codes, &base, st->a.size)
		|| complex_radix(st, log, codes, base))
		return (free(codes), 1);
	return (free(codes), 0);
}

static int	build_codes(int *codes, int *best_base, size_t n)
{
	int			*best_codes;
	size_t		count;
	size_t		best_count;
	int			base;

	best_codes = malloc(n * sizeof(*best_codes));
	if (!best_codes)
		return (1);
	best_count = 0;
	base = 2;
	while (base <= 11)
	{
		if (eval_base(codes, n, base, &count))
			return (free(best_codes), 1);
		if (!best_count || count < best_count)
		{
			ft_memcpy(best_codes, codes, n * sizeof(*best_codes));
			*best_base = base;
			best_count = count;
		}
		base++;
	}
	ft_memcpy(codes, best_codes, n * sizeof(*codes));
	return (free(best_codes), 0);
}

static int	eval_base(int *codes, size_t n, int base, size_t *count)
{
	t_stacks	trial_st;
	t_op_log	trial_log;
	size_t		i;

	i = 0;
	while (i < n)
	{
		codes[i] = (int)i;
		i++;
	}
	if (ps_stacks_init(&trial_st, codes, n))
		return (1);
	ps_op_log_init(&trial_log);
	if (complex_radix(&trial_st, &trial_log, codes, base))
		return (ps_op_log_destroy(&trial_log),
			ps_stacks_destroy(&trial_st), 1);
	*count = trial_log.count;
	ps_stack_copy_ranks(&trial_st.a, 0, codes);
	return (ps_op_log_destroy(&trial_log), ps_stacks_destroy(&trial_st), 0);
}
