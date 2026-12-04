/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_internal.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 15:17:29 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 13:53:33 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMPLEX_INTERNAL_H
# define COMPLEX_INTERNAL_H
# include "ps_op.h"
# include "ps_stack.h"

typedef struct s_radix_key
{
	const int	*codes;
	int			base;
	int			place;
}	t_radix_key;

/* a has dense ranks, b is empty, and codes has one entry per rank. */
/* st and log are live; base is 2..11; failure may leave a prefix. */
int	complex_radix(t_stacks *st, t_op_log *log,
		const int *codes, int base);

#endif
