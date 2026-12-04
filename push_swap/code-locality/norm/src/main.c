/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "input/input.h"
#include "plan/plan.h"
#include "output.h"
#include "libft.h"
#include <stdlib.h>
#include <unistd.h>

static int	finish(int *ranks, t_op *operations, int failed);

int	main(int argc, char **argv)
{
	t_input		input;
	t_program	program;

	input = read_input(argc, argv);
	ft_bzero(&program, sizeof(program));
	if (input.status == INPUT_ERROR)
		return (finish(input.ranks, program.operations, 1));
	if (input.status == INPUT_EMPTY)
		return (finish(input.ranks, program.operations, 0));
	program = build_program(&input);
	if (!program.ok)
		return (finish(input.ranks, program.operations, 1));
	if (write_program(&program))
		return (finish(input.ranks, program.operations, 1));
	if (input.bench && write_benchmark(&input, &program))
		return (finish(input.ranks, program.operations, 1));
	return (finish(input.ranks, program.operations, 0));
}

/* Release owned arrays on every exit path and report errors on stderr. */
static int	finish(int *ranks, t_op *operations, int failed)
{
	free(ranks);
	free(operations);
	if (failed)
		ft_putnstr_fd("Error\n", STDERR_FILENO, 6);
	return (failed);
}
