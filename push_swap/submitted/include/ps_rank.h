/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_rank.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/14 18:39:34 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/17 09:12:43 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PS_RANK_H
# define PS_RANK_H
# include <stddef.h>

/* values holds n distinct ints when n is nonzero. */
/* Success writes ranks 0..n-1; failure leaves values unchanged. */
int	ps_rank_normalize(int *values, size_t n);

#endif
