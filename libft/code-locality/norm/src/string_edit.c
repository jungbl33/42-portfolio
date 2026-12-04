/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_edit.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <limits.h>
#include <stdlib.h>

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	start;
	size_t	end;
	size_t	out_len;
	char	*out;

	start = 0;
	end = ft_strlen(s1);
	while (start < end && ft_strchr(set, (unsigned char)s1[start]))
		start++;
	while (end > start && ft_strchr(set, (unsigned char)s1[end - 1]))
		end--;
	out_len = end - start;
	out = malloc(out_len + 1);
	if (!out)
		return (NULL);
	if (out_len > 0)
		ft_memcpy(out, s1 + start, out_len);
	out[out_len] = '\0';
	return (out);
}

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	size_t	len;
	size_t	i;
	char	*out;

	len = ft_strlen(s);
	if (len > UINT_MAX)
		return (NULL);
	out = malloc(len + 1);
	if (!out)
		return (NULL);
	i = 0;
	while (i < len)
	{
		out[i] = f((unsigned int)i, s[i]);
		i++;
	}
	out[len] = '\0';
	return (out);
}

void	ft_striteri(char *s, void (*f)(unsigned int, char *))
{
	unsigned int	i;

	i = 0;
	while (s[i] != '\0')
	{
		f(i, s + i);
		i++;
	}
}
