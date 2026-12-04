/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   benchmark.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 20:57:07 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/17 09:11:17 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "ps_benchmark.h"
#include "ps_disorder.h"
#include "ps_op.h"
#include "ps_options.h"
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

#define PCT_SCALE 10000U

static void			select_labels(t_strategy requested, t_strategy effective,
						const char **name, const char **complexity);
static unsigned int	disorder_pct(const t_disorder *d);
static int			write_counts(const t_op_log *log);
static unsigned int	op_count(const t_op_log *log, t_op op);

int	ps_benchmark_write(t_strategy requested, t_strategy effective,
		const t_disorder *d, const t_op_log *log)
{
	const char		*name;
	const char		*complexity;
	unsigned int	pct;
	char			frac[3];

	select_labels(requested, effective, &name, &complexity);
	pct = disorder_pct(d);
	frac[0] = (char)('0' + (pct % 100 / 10));
	frac[1] = (char)('0' + (pct % 10));
	frac[2] = '\0';
	if (ft_dprintf(STDERR_FILENO, "[bench] disorder: %u.%s%%\n", pct
			/ 100, frac) < 0)
		return (1);
	if (ft_dprintf(STDERR_FILENO, "[bench] strategy: %s / %s\n", name,
			complexity) < 0)
		return (1);
	return (write_counts(log));
}

static void	select_labels(t_strategy requested, t_strategy effective,
		const char **name, const char **complexity)
{
	if (requested == STRATEGY_SIMPLE)
		*name = "Simple";
	else if (requested == STRATEGY_MEDIUM)
		*name = "Medium";
	else if (requested == STRATEGY_COMPLEX)
		*name = "Complex";
	else
		*name = "Adaptive";
	if (effective == STRATEGY_SIMPLE)
		*complexity = "O(n²)";
	else if (effective == STRATEGY_MEDIUM)
		*complexity = "O(n√n)";
	else
		*complexity = "O(n log n)";
}

/* pct stores hundredths of a percent without overflowing multiplication. */
static unsigned int	disorder_pct(const t_disorder *d)
{
	uintmax_t		rem;
	uintmax_t		gap;
	unsigned int	pct;
	unsigned int	i;

	if (!d->pairs)
		return (0);
	rem = 0;
	gap = d->pairs - d->inversions;
	pct = 0;
	i = PCT_SCALE;
	while (i--)
	{
		if (rem >= gap)
		{
			rem -= gap;
			pct++;
		}
		else
			rem += d->inversions;
	}
	if (rem >= (d->pairs / 2) + (d->pairs % 2))
		pct++;
	return (pct);
}

static int	write_counts(const t_op_log *log)
{
	if (ft_dprintf(STDERR_FILENO, "[bench] total_ops: %u\n",
			(unsigned int)log->count) < 0)
		return (1);
	if (ft_dprintf(STDERR_FILENO,
			"[bench] sa: %u  sb: %u  ss: %u  pa: %u  pb: %u\n",
			op_count(log, OP_SA), op_count(log, OP_SB),
			op_count(log, OP_SS), op_count(log, OP_PA),
			op_count(log, OP_PB)) < 0)
		return (1);
	return (ft_dprintf(STDERR_FILENO,
			"[bench] ra: %u  rb: %u  rr: %u  rra: %u  rrb: %u  rrr: %u\n",
			op_count(log, OP_RA), op_count(log, OP_RB),
			op_count(log, OP_RR), op_count(log, OP_RRA),
			op_count(log, OP_RRB), op_count(log, OP_RRR)) < 0);
}

static unsigned int	op_count(const t_op_log *log, t_op op)
{
	size_t			i;
	unsigned int	n;

	n = 0;
	i = 0;
	while (i < log->count)
	{
		if (log->items[i] == op)
			n++;
		i++;
	}
	return (n);
}
