#include "libft.h"
#include <stdint.h>
#include <stdlib.h>

void *ft_memset(void *s, int c, size_t n)
{
    unsigned char *dst = s;
    const unsigned char byte = (unsigned char)c;

    for (size_t i = 0; i < n; i++)
        dst[i] = byte;
    return s;
}

void ft_bzero(void *s, size_t n)
{
    ft_memset(s, 0, n);
}

void *ft_memcpy(void *dest, const void *src, size_t n)
{
    unsigned char *d = dest;
    const unsigned char *s = src;

    for (size_t i = 0; i < n; i++)
        d[i] = s[i];
    return dest;
}

void *ft_memmove(void *dest, const void *src, size_t n)
{
    unsigned char *d = dest;
    const unsigned char *s = src;

    if (d == s || n == 0)
        return dest;
    /* Compare uintptr_t so non-array pointers do not rely on < UB or void* math. */
    if ((uintptr_t)d < (uintptr_t)s) {
        for (size_t i = 0; i < n; i++)
            d[i] = s[i];
    } else {
        while (n--)
            d[n] = s[n];
    }
    return dest;
}

void *ft_memchr(const void *s, int c, size_t n)
{
    const unsigned char *bytes = s;
    const unsigned char target = (unsigned char)c;

    for (size_t i = 0; i < n; i++) {
        if (bytes[i] == target)
            return (void *)(bytes + i);
    }
    return NULL;
}

int ft_memcmp(const void *s1, const void *s2, size_t n)
{
    const unsigned char *a = s1;
    const unsigned char *b = s2;

    for (size_t i = 0; i < n; i++) {
        if (a[i] != b[i])
            return a[i] - b[i];
    }
    return 0;
}

void *ft_calloc(size_t nmemb, size_t size)
{
    if (size != 0 && nmemb > SIZE_MAX / size)
        return NULL;
    const size_t total = nmemb * size;
    if (total == 0)
        return malloc(1);
    void *mem = malloc(total);
    if (!mem)
        return NULL;
    return ft_memset(mem, 0, total);
}
