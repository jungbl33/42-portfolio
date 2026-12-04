#include "libft.h"
#include <limits.h>
#include <stdbool.h>
#include <unistd.h>

static bool write_all(int fd, const char *buf, size_t len)
{
    while (len > 0) {
        const size_t chunk = len > INT_MAX ? INT_MAX : len;
        const ssize_t written = write(fd, buf, chunk);
        if (written <= 0)
            return false;
        buf += written;
        len -= (size_t)written;
    }
    return true;
}

void ft_putchar_fd(char c, int fd)
{
    write_all(fd, &c, 1);
}

void ft_putstr_fd(char *s, int fd)
{
    write_all(fd, s, ft_strlen(s));
}

void ft_putendl_fd(char *s, int fd)
{
    if (write_all(fd, s, ft_strlen(s)))
        write_all(fd, "\n", 1);
}

void ft_putnbr_fd(int n, int fd)
{
    unsigned int mag = n < 0 ? 0u - (unsigned int)n : (unsigned int)n;
    char buf[32];
    size_t pos = sizeof(buf);

    do {
        buf[--pos] = (char)('0' + mag % 10);
        mag /= 10;
    } while (mag > 0);
    if (n < 0)
        buf[--pos] = '-';
    write_all(fd, buf + pos, sizeof(buf) - pos);
}
