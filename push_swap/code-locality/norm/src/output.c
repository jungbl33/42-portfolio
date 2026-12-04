/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:20:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "output.h"
#include "libft.h"
#include <stdio.h>
#include <unistd.h>

static const char	*op_name(t_op op);

int	write_program(const t_program *program)
{
	char		buf[BUFSIZ];
	size_t		used;
	size_t		i;
	size_t		len;
	const char	*name;

	used = 0;
	i = 0;
	while (i < program->count)
	{
		name = op_name(program->operations[i++]);
		len = ft_strlen(name);
		if (used + len > sizeof(buf))
		{
			if (ft_putnstr_fd(buf, STDOUT_FILENO, used) < 0)
				return (1);
			used = 0;
		}
		ft_memcpy(buf + used, name, len);
		used += len;
	}
	if (used > 0 && ft_putnstr_fd(buf, STDOUT_FILENO, used) < 0)
		return (1);
	return (0);
}

static const char	*op_name(t_op op)
{
	if (op == OP_SA)
		return ("sa\n");
	if (op == OP_SB)
		return ("sb\n");
	if (op == OP_SS)
		return ("ss\n");
	if (op == OP_PA)
		return ("pa\n");
	if (op == OP_PB)
		return ("pb\n");
	if (op == OP_RA)
		return ("ra\n");
	if (op == OP_RB)
		return ("rb\n");
	if (op == OP_RR)
		return ("rr\n");
	if (op == OP_RRA)
		return ("rra\n");
	if (op == OP_RRB)
		return ("rrb\n");
	return ("rrr\n");
}
