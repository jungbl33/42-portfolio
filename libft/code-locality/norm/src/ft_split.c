/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jungblee <jungblee@student.42gyeongsan.kr> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:00:00 by jungblee          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:00 by jungblee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdint.h>
#include <stdlib.h>

static size_t	count_words(char const *s, char c);
static char		*dup_word(char const **cursor, char c);
static char		**free_words(char **words, size_t filled);

char	**ft_split(char const *s, char c)
{
	char	**words;
	size_t	count;
	size_t	filled;

	count = count_words(s, c);
	if (count > SIZE_MAX / sizeof(char *) - 1)
		return (NULL);
	words = malloc((count + 1) * sizeof(*words));
	if (!words)
		return (NULL);
	filled = 0;
	while (filled < count)
	{
		while (*s == c)
			s++;
		words[filled] = dup_word(&s, c);
		if (!words[filled])
			return (free_words(words, filled));
		filled++;
	}
	words[filled] = NULL;
	return (words);
}

static size_t	count_words(char const *s, char c)
{
	size_t	count;

	count = 0;
	while (*s != '\0')
	{
		while (*s == c)
			s++;
		if (*s != '\0')
			count++;
		while (*s != '\0' && *s != c)
			s++;
	}
	return (count);
}

static char	*dup_word(char const **cursor, char c)
{
	char const	*start;
	size_t		len;
	char		*word;

	start = *cursor;
	len = 0;
	while (start[len] != '\0' && start[len] != c)
		len++;
	word = malloc(len + 1);
	if (!word)
		return (NULL);
	ft_memcpy(word, start, len);
	word[len] = '\0';
	*cursor = start + len;
	return (word);
}

static char	**free_words(char **words, size_t filled)
{
	while (filled > 0)
		free(words[--filled]);
	free(words);
	return (NULL);
}
