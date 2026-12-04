/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INPUT_H
# define INPUT_H
# include <stdbool.h>
# include <stddef.h>
# include <stdint.h>

typedef enum e_strategy_req
{
	REQ_ADAPTIVE,
	REQ_SIMPLE,
	REQ_MEDIUM,
	REQ_COMPLEX
}	t_strategy_req;

typedef enum e_input_status
{
	INPUT_OK,
	INPUT_EMPTY,
	INPUT_ERROR
}	t_input_status;

typedef struct s_disorder
{
	uintmax_t	inversions;
	uintmax_t	pairs;
}	t_disorder;

typedef struct s_input
{
	t_input_status	status;
	int				*ranks;
	size_t			count;
	t_strategy_req	requested;
	bool			bench;
	t_disorder		disorder;
}	t_input;

/* Return normalized ranks on INPUT_OK; disorder is measured when requested is
 * REQ_ADAPTIVE or bench is true (otherwise {0, 0}). */
t_input	read_input(int argc, char **argv);

#endif
