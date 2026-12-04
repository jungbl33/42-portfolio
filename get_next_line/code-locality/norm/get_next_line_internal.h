/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_internal.h                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_INTERNAL_H
# define GET_NEXT_LINE_INTERNAL_H
# include "get_next_line.h"
# include <stdbool.h>
# include <stddef.h>

# if BUFFER_SIZE > 0
#  define GNL_BUF_LEN BUFFER_SIZE
# else
#  define GNL_BUF_LEN 1
# endif

typedef struct s_cache
{
	char	bytes[GNL_BUF_LEN];
	size_t	cursor;
	size_t	buffered;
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

#endif
