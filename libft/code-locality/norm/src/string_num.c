/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_num.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:45:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/* Accumulate negative to handle INT_MIN without signed overflow. */
int	ft_atoi(const char *nptr)
{
	int	neg;
	int	acc;

	while (*nptr == ' ' || (unsigned)(*nptr - '\t') <= '\r' - '\t')
		nptr++;
	neg = (*nptr == '-');
	if (neg || *nptr == '+')
		nptr++;
	acc = 0;
	while (ft_isdigit((unsigned char)*nptr))
	{
		acc = acc * 10 - (*nptr - '0');
		nptr++;
	}
	if (neg)
		return (acc);
	return (-acc);
}

char	*ft_itoa(int n)
{
	unsigned int	mag;
	char			digits[32];
	size_t			pos;

	mag = (unsigned int)n;
	if (n < 0)
		mag = 0u - mag;
	pos = sizeof(digits);
	digits[--pos] = '\0';
	if (mag == 0)
		digits[--pos] = '0';
	while (mag > 0)
	{
		digits[--pos] = (char)('0' + mag % 10);
		mag /= 10;
	}
	if (n < 0)
		digits[--pos] = '-';
	return (ft_strdup(digits + pos));
}
