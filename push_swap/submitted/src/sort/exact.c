/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exact.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/23 14:17:22 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 18:54:45 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ftstring.h"
#include "sort_internal.h"

#define EXACT_DEPTH 8
/* Six split positions followed by five base-5 ranks need keys 0..18749. */
#define EXACT_KEYS 18750

typedef enum e_search_result
{
	SEARCH_MISS,
	SEARCH_FOUND,
	SEARCH_FAILURE
}	t_search;

static t_search	find_path(const t_stacks *src, t_op_log *path);
/* Prune states seen with an equal or larger remaining depth. */
static t_search	depth_search(t_stacks *st, t_op_log *path,
					unsigned char *seen, size_t remaining);
static t_search	try_op(t_stacks *st, t_op_log *path,
					unsigned char *seen, size_t remaining);
static size_t	state_key(const t_stacks *st);

int	sort_exact(t_stacks *st, t_op_log *log)
{
	t_op_log	path;
	t_op		items[EXACT_DEPTH];
	size_t		i;

	if (st->a.size < 2)
		return (0);
	path.items = items;
	path.count = 0;
	path.capacity = EXACT_DEPTH;
	if (find_path(st, &path) != SEARCH_FOUND)
		return (1);
	i = 0;
	while (i < path.count)
	{
		if (ps_op_apply(st, log, path.items[i]))
			return (1);
		i++;
	}
	return (0);
}

static t_search	find_path(const t_stacks *src, t_op_log *path)
{
	unsigned char	seen[EXACT_KEYS];
	t_stacks		trial;
	int				ranks[SORT_EXACT_LIMIT];
	size_t			limit;
	t_search		result;

	ps_stack_copy_ranks(&src->a, 0, ranks);
	if (ps_stacks_init(&trial, ranks, src->a.size))
		return (SEARCH_FAILURE);
	limit = 0;
	result = SEARCH_MISS;
	while (limit <= EXACT_DEPTH && result == SEARCH_MISS)
	{
		path->count = 0;
		ft_bzero(seen, sizeof(seen));
		result = depth_search(&trial, path, seen, limit++);
	}
	return (ps_stacks_destroy(&trial), result);
}

static t_search	depth_search(t_stacks *st, t_op_log *path,
		unsigned char *seen, size_t remaining)
{
	size_t		key;
	t_op		op;
	t_search	result;

	if (!st->b.size && ps_stack_is_sorted(&st->a))
		return (SEARCH_FOUND);
	if (!remaining)
		return (SEARCH_MISS);
	key = state_key(st);
	if (seen[key] >= remaining)
		return (SEARCH_MISS);
	seen[key] = (unsigned char)remaining;
	op = OP_SA;
	while (op <= OP_RRR)
	{
		path->items[path->count] = op++;
		result = try_op(st, path, seen, remaining);
		if (result != SEARCH_MISS)
			return (result);
	}
	return (SEARCH_MISS);
}

static t_search	try_op(t_stacks *st, t_op_log *path,
		unsigned char *seen, size_t remaining)
{
	const t_op	inverse[OP_RRR + 1] = {OP_SA, OP_SB, OP_SS, OP_PB,
		OP_PA, OP_RRA, OP_RRB, OP_RRR, OP_RA, OP_RB, OP_RR};
	t_op_log	scratch;
	size_t		before;
	t_op		op;
	t_search	result;

	ps_op_log_init(&scratch);
	op = path->items[path->count];
	before = state_key(st);
	if (ps_op_apply(st, &scratch, op))
		return (ps_op_log_destroy(&scratch), SEARCH_FAILURE);
	if (state_key(st) == before)
		return (ps_op_log_destroy(&scratch), SEARCH_MISS);
	path->count++;
	result = depth_search(st, path, seen, remaining - 1);
	if (result == SEARCH_MISS)
	{
		path->count--;
		if (ps_op_apply(st, &scratch, inverse[op]))
			result = SEARCH_FAILURE;
	}
	return (ps_op_log_destroy(&scratch), result);
}

static size_t	state_key(const t_stacks *st)
{
	int		ranks[SORT_EXACT_LIMIT];
	size_t	i;
	size_t	key;
	size_t	n;

	n = st->a.size + st->b.size;
	if (st->a.size)
		ps_stack_copy_ranks(&st->a, 0, ranks);
	if (st->b.size)
		ps_stack_copy_ranks(&st->b, 0, ranks + st->a.size);
	key = st->a.size;
	i = 0;
	while (i < n)
	{
		key = (key * SORT_EXACT_LIMIT) + (size_t)ranks[i];
		i++;
	}
	return (key);
}
