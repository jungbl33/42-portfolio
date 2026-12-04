#include "libft.h"
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>

char *ft_strdup(const char *s)
{
    const size_t size = ft_strlen(s) + 1;
    char *copy = malloc(size);
    if (!copy)
        return NULL;
    return ft_memcpy(copy, s, size);
}

char *ft_substr(char const *s, unsigned int start, size_t len)
{
    const size_t s_len = ft_strlen(s);
    size_t sub_len = 0;

    if (start < s_len) {
        const size_t avail = s_len - start;
        sub_len = avail < len ? avail : len;
    }
    char *out = malloc(sub_len + 1);
    if (!out)
        return NULL;
    if (sub_len > 0) /* Avoid forming s + start past the terminating null */
        ft_memcpy(out, s + start, sub_len);
    out[sub_len] = '\0';
    return out;
}

char *ft_strjoin(char const *s1, char const *s2)
{
    const size_t len1 = ft_strlen(s1);
    const size_t len2 = ft_strlen(s2);
    if (len1 > SIZE_MAX - len2 - 1)
        return NULL;
    char *out = malloc(len1 + len2 + 1);
    if (!out)
        return NULL;
    ft_memcpy(out, s1, len1);
    ft_memcpy(out + len1, s2, len2 + 1);
    return out;
}

char *ft_strtrim(char const *s1, char const *set)
{
    size_t start = 0;
    size_t end = ft_strlen(s1);

    while (start < end && ft_strchr(set, (unsigned char)s1[start]))
        start++;
    while (end > start && ft_strchr(set, (unsigned char)s1[end - 1]))
        end--;
    const size_t out_len = end - start;
    char *out = malloc(out_len + 1);
    if (!out)
        return NULL;
    if (out_len > 0)
        ft_memcpy(out, s1 + start, out_len);
    out[out_len] = '\0';
    return out;
}

char **ft_split(char const *s, char c)
{
    size_t word_count = 0;
    for (const char *scan = s; *scan != '\0';) {
        while (*scan == c)
            scan++;
        if (*scan != '\0')
            word_count++;
        while (*scan != '\0' && *scan != c)
            scan++;
    }

    if (word_count > SIZE_MAX / sizeof(char *) - 1)
        return NULL;
    char **words = malloc((word_count + 1) * sizeof(*words));
    if (!words)
        return NULL;

    size_t filled = 0;
    while (filled < word_count) {
        while (*s == c)
            s++;
        size_t word_len = 0;
        while (s[word_len] != '\0' && s[word_len] != c)
            word_len++;
        words[filled] = malloc(word_len + 1);
        if (!words[filled]) {
            while (filled > 0)
                free(words[--filled]);
            free(words);
            return NULL;
        }
        ft_memcpy(words[filled], s, word_len);
        words[filled][word_len] = '\0';
        filled++;
        s += word_len;
    }
    words[filled] = NULL;
    return words;
}

char *ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
    const size_t len = ft_strlen(s);
    if (len > UINT_MAX)
        return NULL;
    char *out = malloc(len + 1);
    if (!out)
        return NULL;
    for (size_t i = 0; i < len; i++)
        out[i] = f((unsigned int)i, s[i]);
    out[len] = '\0';
    return out;
}

void ft_striteri(char *s, void (*f)(unsigned int, char *))
{
    for (unsigned int i = 0; s[i] != '\0'; i++)
        f(i, s + i);
}

int ft_atoi(const char *nptr)
{
    while (*nptr == ' ' || (unsigned)(*nptr - '\t') <= '\r' - '\t')
        nptr++;
    const int negative = (*nptr == '-');
    if (negative || *nptr == '+')
        nptr++;
    int acc = 0; /* Accumulate negative to accept INT_MIN without signed overflow */
    while (ft_isdigit((unsigned char)*nptr))
        acc = acc * 10 - (*nptr++ - '0');
    return negative ? acc : -acc;
}

char *ft_itoa(int n)
{
    unsigned int mag = n < 0 ? 0u - (unsigned int)n : (unsigned int)n;
    char digits[32];
    size_t pos = sizeof(digits);

    do {
        digits[--pos] = (char)('0' + mag % 10);
        mag /= 10;
    } while (mag > 0);
    if (n < 0)
        digits[--pos] = '-';

    const size_t len = sizeof(digits) - pos;
    char *out = malloc(len + 1);
    if (!out)
        return NULL;
    ft_memcpy(out, digits + pos, len);
    out[len] = '\0';
    return out;
}
