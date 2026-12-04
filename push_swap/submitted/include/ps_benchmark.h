/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_benchmark.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 09:12:11 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/17 09:12:22 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PS_BENCHMARK_H
# define PS_BENCHMARK_H
# include "ps_disorder.h"
# include "ps_op.h"
# include "ps_options.h"

/* requested is valid, effective is concrete, and d and log are live. */
/* Failure may leave a benchmark prefix on stderr. */
int	ps_benchmark_write(t_strategy requested, t_strategy effective,
		const t_disorder *d, const t_op_log *log);

#endif
