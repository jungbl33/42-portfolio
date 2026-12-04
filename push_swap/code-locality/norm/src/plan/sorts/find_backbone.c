/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_backbone.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "medium_internal.h"
#include "libft.h"
#include <stdint.h>
#include <stdlib.h>

static void	build_backbone(const t_stacks *stacks, char *keep, int *work);
static void	backbone_order(const t_stacks *stacks, t_lis *lis, int *work);
static void	extend_backbone(t_lis *lis, int rank);

char	*find_backbone(const t_stacks *stacks)
{
	char	*keep;
	int		*work;
	size_t	n;

	n = stacks->size[STACK_A];
	if (n > SIZE_MAX / sizeof(int) / 3)
		return (NULL);
	keep = ft_calloc(n, sizeof(*keep));
	if (!keep)
		return (NULL);
	work = malloc(n * 3 * sizeof(*work));
	if (!work)
	{
		free(keep);
		return (NULL);
	}
	build_backbone(stacks, keep, work);
	free(work);
	return (keep);
}

static void	build_backbone(const t_stacks *stacks, char *keep, int *work)
{
	t_lis	lis;
	size_t	i;
	int		rank;

	backbone_order(stacks, &lis, work);
	i = 0;
	while (i < stacks->size[STACK_A])
		extend_backbone(&lis, lis.ranks[i++]);
	rank = lis.tails[lis.length - 1];
	while (rank >= 0)
	{
		keep[rank] = 1;
		rank = lis.previous[rank];
	}
}

static void	backbone_order(const t_stacks *stacks, t_lis *lis, int *work)
{
	size_t	n;
	size_t	zero;
	size_t	i;

	n = stacks->size[STACK_A];
	lis->ranks = work;
	lis->tails = work + n;
	lis->previous = work + 2 * n;
	lis->length = 0;
	zero = stack_locate(stacks, STACK_A, 0);
	i = 0;
	while (i < n)
	{
		lis->ranks[i] = stack_at(stacks, STACK_A,
				zero + i - n * (zero + i >= n));
		i++;
	}
}

static void	extend_backbone(t_lis *lis, int rank)
{
	size_t	lo;
	size_t	hi;
	size_t	mid;

	lo = 0;
	hi = lis->length;
	while (lo < hi)
	{
		mid = lo + (hi - lo) / 2;
		if (lis->tails[mid] < rank)
			lo = mid + 1;
		else
			hi = mid;
	}
	lis->previous[rank] = -1;
	if (lo)
		lis->previous[rank] = lis->tails[lo - 1];
	lis->tails[lo] = rank;
	if (lo == lis->length)
		lis->length++;
}
