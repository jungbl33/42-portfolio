/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   small.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:45:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "small_internal.h"
#include "libft.h"
#include <stdbool.h>

static void		init_small_ctx(t_small_ctx *ctx, const t_stacks *src);
static bool		search_small(t_small_ctx *ctx, size_t depth);
static bool		try_small_op(t_small_ctx *ctx, size_t depth, t_op op,
					size_t before);
static size_t	state_key(const t_stacks *trial);

int	sort_small(t_stacks *stacks, t_commands *commands)
{
	t_small_ctx	ctx;
	size_t		i;

	init_small_ctx(&ctx, stacks);
	while (ctx.limit <= SMALL_MAX_DEPTH)
	{
		ft_bzero(ctx.seen, sizeof(ctx.seen));
		if (search_small(&ctx, 0))
			break ;
		ctx.limit++;
	}
	if (ctx.limit > SMALL_MAX_DEPTH)
		return (1);
	i = 0;
	while (i < ctx.limit)
		if (emit_op(stacks, commands, ctx.path[i++]))
			return (1);
	return (0);
}

static void	init_small_ctx(t_small_ctx *ctx, const t_stacks *src)
{
	size_t	n;
	size_t	i;

	n = src->size[STACK_A];
	ft_bzero(&ctx->trial, sizeof(ctx->trial));
	ctx->trial.cells = ctx->cells;
	ctx->trial.capacity = n;
	ctx->trial.size[STACK_A] = n;
	ctx->goal = n;
	ctx->limit = 0;
	i = 0;
	while (i < n)
	{
		ctx->cells[i] = stack_at(src, STACK_A, i);
		ctx->goal = ctx->goal * SMALL_MAX_N + i;
		i++;
	}
}

static bool	search_small(t_small_ctx *ctx, size_t depth)
{
	size_t	key;
	t_op	op;

	key = state_key(&ctx->trial);
	if (key == ctx->goal)
		return (true);
	if (depth == ctx->limit || ctx->seen[key] >= ctx->limit - depth)
		return (false);
	ctx->seen[key] = (unsigned char)(ctx->limit - depth);
	op = OP_SA;
	while (op <= OP_RRR)
	{
		if (try_small_op(ctx, depth, op, key))
			return (true);
		op = (t_op)(op + 1);
	}
	return (false);
}

static bool	try_small_op(t_small_ctx *ctx, size_t depth, t_op op,
		size_t before)
{
	stacks_apply(&ctx->trial, op);
	if (state_key(&ctx->trial) == before)
		return (false);
	ctx->path[depth] = op;
	if (search_small(ctx, depth + 1))
		return (true);
	stacks_apply(&ctx->trial, op_inverse(op));
	return (false);
}

static size_t	state_key(const t_stacks *trial)
{
	size_t		key;
	size_t		i;
	t_stack_id	side;

	key = trial->size[STACK_A];
	side = STACK_A;
	while (side <= STACK_B)
	{
		i = 0;
		while (i < trial->size[side])
			key = key * SMALL_MAX_N + (size_t)stack_at(trial, side, i++);
		side = (t_stack_id)(side + 1);
	}
	return (key);
}
