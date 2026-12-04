/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/14 18:39:55 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/17 09:11:10 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_adaptive.h"

static int	ratio_below_one_over(const t_disorder *d, uintmax_t den);

t_strategy	ps_adaptive_select(const t_disorder *d)
{
	if (!d->pairs || ratio_below_one_over(d, 5))
		return (STRATEGY_SIMPLE);
	if (ratio_below_one_over(d, 2))
		return (STRATEGY_MEDIUM);
	return (STRATEGY_COMPLEX);
}

static int	ratio_below_one_over(const t_disorder *d, uintmax_t den)
{
	uintmax_t	q;

	q = d->pairs / den;
	if (d->inversions < q)
		return (1);
	if (d->inversions > q)
		return (0);
	return (d->pairs % den);
}
