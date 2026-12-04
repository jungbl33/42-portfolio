/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_input.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 17:07:20 by jungblee          #+#    #+#             */
/*   Updated: 2026/07/17 09:12:30 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PS_INPUT_H
# define PS_INPUT_H
# include <stddef.h>

/* args is NULL-terminated; values and n are valid output pointers. */
/* On success caller owns *values; failure leaves NULL and zero. */
int	ps_input_parse(char *const *args, int **values, size_t *n);

#endif
