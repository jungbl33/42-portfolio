/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_internal.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INPUT_INTERNAL_H
# define INPUT_INTERNAL_H
# include "input.h"

typedef struct s_int_vec
{
	int		*data;
	size_t	count;
	size_t	capacity;
}	t_int_vec;

typedef struct s_pair
{
	int		value;
	size_t	index;
}	t_pair;

typedef struct s_range
{
	size_t	left;
	size_t	middle;
	size_t	end;
}	t_range;

int		read_integers(int first, int argc, char **argv, t_int_vec *vec);
int		normalize(int *ranks, size_t n);
int		measure_disorder(const int *ranks, size_t count, t_disorder *out);

#endif
