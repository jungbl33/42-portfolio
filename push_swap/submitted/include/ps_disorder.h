/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_disorder.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/14 18:38:22 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/17 09:12:17 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PS_DISORDER_H
# define PS_DISORDER_H
# include <stddef.h>
# include <stdint.h>

typedef struct s_disorder
{
	uintmax_t	inversions;
	uintmax_t	pairs;
}				t_disorder;

/* ranks holds a permutation of 0..n-1; result is valid. */
/* Failure leaves result zeroed. */
int				ps_disorder_measure(const int *ranks, size_t n,
					t_disorder *result);

#endif
