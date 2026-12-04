/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:20:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:20:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "output.h"
#include "ft_printf.h"
#include "libft.h"
#include <stdint.h>
#include <unistd.h>

static int			write_header(const t_input *input, const t_program *program,
						unsigned int pct);
static unsigned int	rounded_percentage(t_disorder d);
static unsigned int	shift_add(uintmax_t *rem, uintmax_t pairs, uintmax_t add);
static int			write_counts(const unsigned int count[OP_COUNT]);

int	write_benchmark(const t_input *input, const t_program *program)
{
	unsigned int	count[OP_COUNT];
	size_t			i;

	ft_bzero(count, sizeof(count));
	i = 0;
	while (i < program->count)
	{
		count[program->operations[i]]++;
		i++;
	}
	return (write_header(input, program,
			rounded_percentage(input->disorder))
		|| write_counts(count));
}

static int	write_header(const t_input *input, const t_program *program,
		unsigned int pct)
{
	const char	*names[4];
	const char	*classes[3];
	char		fraction[3];

	names[REQ_ADAPTIVE] = "Adaptive";
	names[REQ_SIMPLE] = "Simple";
	names[REQ_MEDIUM] = "Medium";
	names[REQ_COMPLEX] = "Complex";
	classes[METHOD_SIMPLE] = "O(n²)";
	classes[METHOD_MEDIUM] = "O(n√n)";
	classes[METHOD_COMPLEX] = "O(n log n)";
	fraction[0] = '0' + pct % 100 / 10;
	fraction[1] = '0' + pct % 10;
	fraction[2] = '\0';
	return (ft_dprintf(STDERR_FILENO, "[bench] disorder: %u.%s%%\n",
			pct / 100, fraction) < 0
		|| ft_dprintf(STDERR_FILENO, "[bench] strategy: %s / %s\n",
			names[input->requested], classes[program->method]) < 0
		|| ft_dprintf(STDERR_FILENO, "[bench] total_ops: %u\n",
			(unsigned int)program->count) < 0);
}

/* Compute round(inversions * 10000 / pairs) in 14 overflow-free steps. */
static unsigned int	rounded_percentage(t_disorder d)
{
	unsigned int	pct;
	uintmax_t		rem;
	int				bit;

	if (d.pairs == 0)
		return (0);
	pct = 0;
	rem = 0;
	bit = 13;
	while (bit >= 0)
	{
		pct = pct * 2 + shift_add(&rem, d.pairs, rem);
		if ((10000u >> bit) & 1u)
			pct += shift_add(&rem, d.pairs, d.inversions);
		bit--;
	}
	return (pct + (rem >= d.pairs / 2 + d.pairs % 2));
}

static unsigned int	shift_add(uintmax_t *rem, uintmax_t pairs, uintmax_t add)
{
	if (*rem >= pairs - add)
	{
		*rem -= pairs - add;
		return (1);
	}
	*rem += add;
	return (0);
}

static int	write_counts(const unsigned int count[OP_COUNT])
{
	return (ft_dprintf(STDERR_FILENO,
			"[bench] sa: %u  sb: %u  ss: %u  pa: %u  pb: %u\n",
			count[OP_SA], count[OP_SB], count[OP_SS], count[OP_PA],
			count[OP_PB]) < 0
		|| ft_dprintf(STDERR_FILENO,
			"[bench] ra: %u  rb: %u  rr: %u  rra: %u  rrb: %u  rrr: %u\n",
			count[OP_RA], count[OP_RB], count[OP_RR], count[OP_RRA],
			count[OP_RRB], count[OP_RRR]) < 0);
}
