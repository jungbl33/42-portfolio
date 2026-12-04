/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_input.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:45:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "input.h"
#include "input_internal.h"
#include "libft.h"
#include <stdlib.h>

static t_input	discard_input(t_input *input, int *values);
static int		read_options(t_input *input, int argc, char **argv);
static int		accept_option(t_input *input, const char *arg, bool *seen);
static int		option_mode(const char *arg);

t_input	read_input(int argc, char **argv)
{
	t_input		input;
	t_int_vec	vec;
	int			first;

	ft_bzero(&input, sizeof(input));
	ft_bzero(&vec, sizeof(vec));
	first = read_options(&input, argc, argv);
	if (first < 0 || read_integers(first, argc, argv, &vec))
		return (discard_input(&input, vec.data));
	input.ranks = vec.data;
	input.count = vec.count;
	if (!input.count)
	{
		input.status = INPUT_EMPTY;
		return (input);
	}
	if (normalize(input.ranks, input.count)
		|| ((input.requested == REQ_ADAPTIVE || input.bench)
			&& measure_disorder(input.ranks, input.count, &input.disorder)))
		return (discard_input(&input, input.ranks));
	input.status = INPUT_OK;
	return (input);
}

static t_input	discard_input(t_input *input, int *values)
{
	free(values);
	ft_bzero(input, sizeof(*input));
	input->status = INPUT_ERROR;
	return (*input);
}

static int	read_options(t_input *input, int argc, char **argv)
{
	int		first;
	int		accepted;
	bool	seen;

	first = 1;
	seen = false;
	while (first < argc)
	{
		accepted = accept_option(input, argv[first], &seen);
		if (accepted < 0)
			return (-1);
		if (!accepted)
			break ;
		first++;
	}
	return (first);
}

/* Returns 1 if consumed, 0 if not an option, -1 on duplicate option. */
static int	accept_option(t_input *input, const char *arg, bool *seen)
{
	int	mode;

	if (!ft_strcmp(arg, "--bench"))
	{
		if (input->bench)
			return (-1);
		input->bench = true;
		return (1);
	}
	mode = option_mode(arg);
	if (mode < 0)
		return (0);
	if (*seen)
		return (-1);
	*seen = true;
	input->requested = (t_strategy_req)mode;
	return (1);
}

static int	option_mode(const char *arg)
{
	if (!ft_strcmp(arg, "--simple"))
		return (REQ_SIMPLE);
	if (!ft_strcmp(arg, "--medium"))
		return (REQ_MEDIUM);
	if (!ft_strcmp(arg, "--complex"))
		return (REQ_COMPLEX);
	if (!ft_strcmp(arg, "--adaptive"))
		return (REQ_ADAPTIVE);
	return (-1);
}
