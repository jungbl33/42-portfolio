/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_adaptive.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/14 18:39:05 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/17 09:12:05 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PS_ADAPTIVE_H
# define PS_ADAPTIVE_H
# include "ps_disorder.h"
# include "ps_options.h"

/* d is measured and satisfies inversions <= pairs. */
t_strategy	ps_adaptive_select(const t_disorder *d);

#endif
