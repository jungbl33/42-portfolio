/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 18:58:08 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 15:54:33 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_adaptive.h"
#include "ps_benchmark.h"
#include "ps_disorder.h"
#include "ps_input.h"
#include "ps_op.h"
#include "ps_options.h"
#include "ps_rank.h"
#include "ps_sort.h"
#include "ps_stack.h"
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>

static int	report_error(void);
static int	sort_and_write(const t_options *opts, const int *ranks, size_t n,
				const t_disorder *d);
static int	run_strategy(t_stacks *st, t_op_log *log,
				t_strategy strategy);

int	main(int argc, char **argv)
{
	t_options	opts;
	int			*values;
	size_t		n;
	t_disorder	d;

	if (ps_options_parse(&opts, argc, argv)
		|| ps_input_parse(argv + opts.first_input_arg, &values, &n))
		return (report_error());
	if (ps_rank_normalize(values, n))
		return (free(values), report_error());
	if (!n)
		return (free(values), 0);
	if (((opts.strategy == STRATEGY_ADAPTIVE || opts.bench)
			&& ps_disorder_measure(values, n, &d))
		|| sort_and_write(&opts, values, n, &d))
		return (free(values), report_error());
	return (free(values), 0);
}

static int	sort_and_write(const t_options *opts, const int *ranks, size_t n,
		const t_disorder *d)
{
	t_stacks	st;
	t_op_log	log;
	t_strategy	strategy;

	if (ps_stacks_init(&st, ranks, n))
		return (1);
	ps_op_log_init(&log);
	strategy = opts->strategy;
	if (strategy == STRATEGY_ADAPTIVE)
		strategy = ps_adaptive_select(d);
	if (run_strategy(&st, &log, strategy)
		|| ps_op_log_write(&log)
		|| (opts->bench
			&& ps_benchmark_write(opts->strategy, strategy, d, &log)))
		return (ps_op_log_destroy(&log), ps_stacks_destroy(&st), 1);
	return (ps_op_log_destroy(&log), ps_stacks_destroy(&st), 0);
}

static int	run_strategy(t_stacks *st, t_op_log *log,
		t_strategy strategy)
{
	if (strategy == STRATEGY_SIMPLE)
		return (ps_sort_simple(st, log));
	if (strategy == STRATEGY_MEDIUM)
		return (ps_sort_medium(st, log));
	return (ps_sort_complex(st, log));
}

static int	report_error(void)
{
	write(STDERR_FILENO, "Error\n", 6);
	return (1);
}
