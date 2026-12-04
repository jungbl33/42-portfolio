/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/25 19:40:17 by jungblee          #+#    #+#             */
/*   Updated: 2026/06/25 19:50:29 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stddef.h>
#include <stdlib.h>

void	*ft_memcpy(void *__restrict dest, const void *__restrict src, size_t n)
{
	char		*dest_byte;
	const char	*src_byte;

	dest_byte = dest;
	src_byte = src;
	while (n--)
		*dest_byte++ = *src_byte++;
	return (dest);
}

char	*ft_strndup(const char *s, size_t len)
{
	char	*ret;

	ret = malloc(len + 1);
	if (!ret)
		return (NULL);
	ft_memcpy(ret, s, len);
	ret[len] = '\0';
	return (ret);
}

void	vec_set(t_vector *vec, char *buf, size_t cnt, size_t cap)
{
	free(vec->buf);
	vec->buf = buf;
	vec->cnt = cnt;
	vec->cap = cap;
}

int	vec_grow(t_vector *vec)
{
	char	*grown;
	size_t	cap;

	cap = 2 * vec->cap;
	grown = malloc(cap);
	if (!grown)
		return (-1);
	ft_memcpy(grown, vec->buf, vec->cnt);
	vec_set(vec, grown, vec->cnt, cap);
	return (0);
}

void	vec_clear(t_vector *vec)
{
	vec_set(vec, NULL, 0, 0);
	vec->scanned = 0;
}
