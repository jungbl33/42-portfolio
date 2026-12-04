/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_scan.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len] != '\0')
		len++;
	return (len);
}

char	*ft_strchr(const char *s, int c)
{
	unsigned char	target;

	target = (unsigned char)c;
	while (1)
	{
		if ((unsigned char)*s == target)
			return ((char *)s);
		if (*s == '\0')
			return (NULL);
		s++;
	}
}

char	*ft_strrchr(const char *s, int c)
{
	unsigned char	target;
	const char		*last;

	target = (unsigned char)c;
	last = NULL;
	while (1)
	{
		if ((unsigned char)*s == target)
			last = s;
		if (*s == '\0')
			return ((char *)last);
		s++;
	}
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	const unsigned char	*a;
	const unsigned char	*b;
	size_t				i;

	a = (const unsigned char *)s1;
	b = (const unsigned char *)s2;
	i = 0;
	while (i < n)
	{
		if (a[i] != b[i] || a[i] == '\0')
			return (a[i] - b[i]);
		i++;
	}
	return (0);
}

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	needle_len;
	size_t	i;
	size_t	j;

	if (*little == '\0')
		return ((char *)big);
	needle_len = ft_strlen(little);
	if (needle_len > len)
		return (NULL);
	i = 0;
	while (i <= len - needle_len && big[i] != '\0')
	{
		j = 0;
		while (j < needle_len && big[i + j] == little[j])
			j++;
		if (j == needle_len)
			return ((char *)(big + i));
		i++;
	}
	return (NULL);
}
