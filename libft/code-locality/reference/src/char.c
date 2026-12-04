#include "libft.h"

int ft_isalpha(int c)
{
    return (unsigned)(c | 0x20) - 'a' <= 'z' - 'a'; /* Case-fold ASCII bit */
}

int ft_isdigit(int c)
{
    return (unsigned)c - '0' <= '9' - '0';
}

int ft_isalnum(int c)
{
    return ft_isalpha(c) || ft_isdigit(c);
}

int ft_isascii(int c)
{
    return (unsigned)c <= 0x7f;
}

int ft_isprint(int c)
{
    return (unsigned)c - 0x20 <= 0x7e - 0x20;
}

int ft_toupper(int c)
{
    if ((unsigned)c - 'a' <= 'z' - 'a')
        return c - ('a' - 'A');
    return c;
}

int ft_tolower(int c)
{
    if ((unsigned)c - 'A' <= 'Z' - 'A')
        return c + ('a' - 'A');
    return c;
}
