/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 20:24:35 by jungblee          #+#    #+#             */
/*   Updated: 2026/06/25 19:50:32 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void		*ft_memcpy(void *__restrict dest, const void *__restrict src,
				size_t n);
char		*ft_strndup(const char *s, size_t len);
void		vec_set(t_vector *vec, char *buf, size_t cnt, size_t cap);
void		vec_clear(t_vector *vec);
int			vec_grow(t_vector *vec);

static int	vec_keep_tail(t_vector *vec);
static int	find_new_line(t_vector *vec);
static int	read_line(t_vector *vec, int fd);

char	*get_next_line(int fd)
{
	static t_vector	vec;
	char			*ret;

	if (!vec.buf)
	{
		vec_set(&vec, malloc(BUFFER_SIZE), 0, BUFFER_SIZE);
		if (!vec.buf)
			return (vec_clear(&vec), NULL);
	}
	if (read_line(&vec, fd) < 0 || !vec.cnt)
		return (vec_clear(&vec), NULL);
	ret = ft_strndup(vec.buf, vec.scanned);
	if (!ret || vec.scanned == vec.cnt)
		return (vec_clear(&vec), ret);
	if (vec_keep_tail(&vec) < 0)
		return (vec_clear(&vec), free(ret), NULL);
	return (ret);
}

static int	read_line(t_vector *vec, int fd)
{
	int		growth;
	ssize_t	n;

	while (!find_new_line(vec))
	{
		growth = (BUFFER_SIZE > vec->cap - vec->cnt && SIZE_MAX / 2 > vec->cap);
		if (growth && vec_grow(vec) < 0)
			return (-1);
		n = read(fd, vec->buf + vec->cnt, BUFFER_SIZE);
		if (n < 0)
			return (-1);
		if (n == 0)
			return (0);
		vec->cnt += n;
	}
	return (0);
}

static int	find_new_line(t_vector *vec)
{
	while (vec->scanned < vec->cnt)
	{
		if (vec->buf[vec->scanned++] == '\n')
			return (1);
	}
	return (0);
}

static int	vec_keep_tail(t_vector *vec)
{
	char	*tail;

	tail = malloc(BUFFER_SIZE);
	if (!tail)
		return (-1);
	ft_memcpy(tail, vec->buf + vec->scanned, vec->cnt - vec->scanned);
	vec_set(vec, tail, vec->cnt - vec->scanned, BUFFER_SIZE);
	vec->scanned = 0;
	return (0);
}
