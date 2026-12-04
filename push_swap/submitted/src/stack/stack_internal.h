/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_internal.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/23 11:14:04 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/23 13:50:25 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STACK_INTERNAL_H
# define STACK_INTERNAL_H
# include "ps_stack.h"

typedef struct s_node
{
	int				rank;
	struct s_node	*prev;
	struct s_node	*next;
}	t_node;

#endif
