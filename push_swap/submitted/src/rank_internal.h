/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank_internal.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/23 11:45:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 11:45:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RANK_INTERNAL_H
# define RANK_INTERNAL_H
# include <stddef.h>

typedef struct s_pair
{
	int			value;
	size_t		index;
}	t_pair;

typedef struct s_run
{
	size_t	left;
	size_t	mid;
	size_t	right;
}	t_run;

#endif
