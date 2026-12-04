/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus_internal.h                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:45:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:45:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_INTERNAL_H
# define GET_NEXT_LINE_BONUS_INTERNAL_H
# include "get_next_line_bonus.h"
# include <stdbool.h>
# include <stddef.h>

typedef struct s_cache
{
	struct s_cache	*next;
	int				fd;
	size_t			cursor;
	size_t			buffered;
	size_t			capacity;
	char			bytes[];
}	t_cache;

typedef struct s_line
{
	char	*bytes;
	size_t	length;
	size_t	capacity;
}	t_line;

typedef enum e_read_status
{
	READ_ERR = -1,
	READ_EOF = 0,
	READ_OK = 1
}	t_read_status;

typedef enum e_step
{
	COPY_FAILED,
	NEED_INPUT,
	LINE_READY
}	t_step;

char	*gnl_read_line(t_cache *cache);

#endif
