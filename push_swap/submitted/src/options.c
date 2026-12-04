/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   options.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 19:19:49 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/17 09:10:20 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ftstring.h"
#include "ps_options.h"

enum		e_opt_rc
{
	OPT_ERR = -1,
	OPT_END = 0,
	OPT_OK = 1
};

static int	parse_option(t_options *opts, const char *arg, int *seen);
static int	strategy_from_arg(const char *arg);

int	ps_options_parse(t_options *opts, int argc, char *const *argv)
{
	int	seen;
	int	rc;
	int	i;

	opts->strategy = STRATEGY_ADAPTIVE;
	opts->bench = 0;
	opts->first_input_arg = 1;
	seen = 0;
	i = 1;
	while (i < argc)
	{
		rc = parse_option(opts, argv[i], &seen);
		if (rc == OPT_ERR)
			return (1);
		if (rc == OPT_END)
			break ;
		i++;
	}
	opts->first_input_arg = i;
	return (0);
}

static int	parse_option(t_options *opts, const char *arg, int *seen)
{
	int	strategy;

	strategy = strategy_from_arg(arg);
	if (strategy >= 0)
	{
		if (*seen)
			return (OPT_ERR);
		*seen = 1;
		opts->strategy = strategy;
		return (OPT_OK);
	}
	if (!ft_strcmp(arg, "--bench"))
	{
		if (opts->bench)
			return (OPT_ERR);
		opts->bench = 1;
		return (OPT_OK);
	}
	return (OPT_END);
}

static int	strategy_from_arg(const char *arg)
{
	if (!ft_strcmp(arg, "--adaptive"))
		return (STRATEGY_ADAPTIVE);
	if (!ft_strcmp(arg, "--simple"))
		return (STRATEGY_SIMPLE);
	if (!ft_strcmp(arg, "--medium"))
		return (STRATEGY_MEDIUM);
	if (!ft_strcmp(arg, "--complex"))
		return (STRATEGY_COMPLEX);
	return (-1);
}
