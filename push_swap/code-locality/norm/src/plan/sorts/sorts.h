/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorts.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SORTS_H
# define SORTS_H
# include "../stack/stack.h"

# define SMALL_MAX_N 5

int	sort_small(t_stacks *stacks, t_commands *commands);
int	sort_simple(t_stacks *stacks, t_commands *commands);
int	sort_medium(t_stacks *stacks, t_commands *commands);
int	sort_complex(t_stacks *stacks, t_commands *commands);

#endif
