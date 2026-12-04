/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_internal.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:45:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMPLEX_INTERNAL_H
# define COMPLEX_INTERNAL_H
# include "../stack/stack.h"

typedef struct s_radix
{
	const int	*codes;
	int			base;
	int			place;
	t_stack_id	src;
	size_t		count;
}	t_radix;

typedef struct s_trials
{
	int		*best_codes;
	int		*arena;
	int		best_base;
	size_t	best_count;
}	t_trials;

typedef struct s_encoding
{
	int	*codes;
	int	base;
}	t_encoding;

/* Sort via enc; commands==NULL counts only, enc.codes==NULL uses identity. */
int	radix_run(t_stacks *stacks, t_commands *commands, t_encoding enc,
		size_t *out_count);

#endif
