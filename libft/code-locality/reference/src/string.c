#include "libft.h"

size_t ft_strlen(const char *s)
{
    size_t len = 0;

    while (s[len] != '\0')
        len++;
    return len;
}

size_t ft_strlcpy(char *dst, const char *src, size_t size)
{
    if (size == 0)
        return ft_strlen(src);
    size_t i = 0;
    while (i + 1 < size && src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
    return i + ft_strlen(src + i);
}

size_t ft_strlcat(char *dst, const char *src, size_t size)
{
    size_t dlen = 0;
    while (dlen < size && dst[dlen] != '\0')
        dlen++;
    if (dlen == size)
        return size + ft_strlen(src);
    size_t i = 0;
    while (dlen + i + 1 < size && src[i] != '\0') {
        dst[dlen + i] = src[i];
        i++;
    }
    dst[dlen + i] = '\0';
    return dlen + i + ft_strlen(src + i);
}

char *ft_strchr(const char *s, int c)
{
    const unsigned char target = (unsigned char)c;

    while (1) {
        if ((unsigned char)*s == target)
            return (char *)s;
        if (*s == '\0')
            return NULL;
        s++;
    }
}

char *ft_strrchr(const char *s, int c)
{
    const unsigned char target = (unsigned char)c;
    const char *last = NULL;

    while (1) {
        if ((unsigned char)*s == target)
            last = s;
        if (*s == '\0')
            return (char *)last;
        s++;
    }
}

int ft_strncmp(const char *s1, const char *s2, size_t n)
{
    const unsigned char *a = (const unsigned char *)s1;
    const unsigned char *b = (const unsigned char *)s2;

    for (size_t i = 0; i < n; i++) {
        if (a[i] != b[i] || a[i] == '\0')
            return a[i] - b[i];
    }
    return 0;
}

char *ft_strnstr(const char *big, const char *little, size_t len)
{
    if (*little == '\0')
        return (char *)big;
    const size_t needle_len = ft_strlen(little);
    if (needle_len > len)
        return NULL;
    for (size_t i = 0; i <= len - needle_len && big[i] != '\0'; i++) {
        size_t j = 0;
        while (j < needle_len && big[i + j] == little[j])
            j++;
        if (j == needle_len)
            return (char *)(big + i);
    }
    return NULL;
}
