/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plan.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLAN_H
# define PLAN_H
# include "../input/input.h"
# include "stack/operation.h"

typedef enum e_sort_method
{
	METHOD_SIMPLE,
	METHOD_MEDIUM,
	METHOD_COMPLEX
}	t_sort_method;

typedef struct s_program
{
	t_op			*operations;
	size_t			count;
	t_sort_method	method;
	bool			ok;
}	t_program;

/* Borrow input; return owned commands on ok=true or discard partial work. */
t_program	build_program(const t_input *input);

#endif
