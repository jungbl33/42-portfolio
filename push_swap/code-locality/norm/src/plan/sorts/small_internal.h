/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   small_internal.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:20:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:45:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SMALL_INTERNAL_H
# define SMALL_INTERNAL_H
# include "sorts.h"

# define SMALL_MAX_DEPTH 8
/* 6 * 5^5 base-5 encodings of (size_a, A..., B...) for n <= 5. */
# define SMALL_STATE_SPACE 18750

typedef struct s_small_ctx
{
	t_stacks		trial;
	int				cells[SMALL_MAX_N * 2];
	unsigned char	seen[SMALL_STATE_SPACE];
	t_op			path[SMALL_MAX_DEPTH];
	size_t			goal;
	size_t			limit;
}	t_small_ctx;

#endif
