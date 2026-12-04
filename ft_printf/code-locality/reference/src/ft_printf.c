#include "ft_printf.h"
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

struct fd_writer {
    int fd;
    unsigned char buf[BUFSIZ];
    size_t buffered;
    int written;
};

static bool write_all_fd(int fd, const unsigned char *data, size_t len)
{
    while (len > 0) {
        const size_t chunk = len > INT_MAX ? INT_MAX : len;
        const ssize_t n = write(fd, data, chunk);
        if (n <= 0)
            return false;
        data += n;
        len -= (size_t)n;
    }
    return true;
}

static bool writer_flush(struct fd_writer *w)
{
    if (w->buffered == 0)
        return true;
    const bool ok = write_all_fd(w->fd, w->buf, w->buffered);
    w->buffered = 0;
    return ok;
}

static bool writer_append(struct fd_writer *w, const char *data, size_t len)
{
    const size_t total = len;
    if (total > (size_t)(INT_MAX - w->written))
        return false;

    size_t nl = len;
    while (nl > 0 && data[nl - 1] != '\n')
        nl--;
    if (nl > 0) {
        if (nl <= sizeof(w->buf) - w->buffered) {
            for (size_t i = 0; i < nl; i++)
                w->buf[w->buffered++] = (unsigned char)data[i];
            if (!writer_flush(w))
                return false;
        } else if (!writer_flush(w)
                   || !write_all_fd(w->fd, (const unsigned char *)data, nl)) {
            return false;
        }
        data += nl;
        len -= nl;
    }
    if (len > sizeof(w->buf) - w->buffered) {
        if (!writer_flush(w) || !write_all_fd(w->fd, (const unsigned char *)data, len))
            return false;
        w->written += (int)total;
        return true;
    }
    for (size_t i = 0; i < len; i++)
        w->buf[w->buffered++] = (unsigned char)data[i];
    w->written += (int)total;
    return true;
}

static char *format_unsigned(uintmax_t value, unsigned int base, const char *digits, char *end)
{
    do {
        *--end = digits[value % base];
        value /= base;
    } while (value > 0);
    return end;
}

static bool emit_spec(struct fd_writer *w, va_list *ap, char spec)
{
    char scratch[sizeof(uintmax_t) * 3];
    char *const end = scratch + sizeof(scratch);

    switch (spec) {
    case '%':
        return writer_append(w, "%", 1);
    case 'c': {
        const char ch = (char)va_arg(*ap, int);
        return writer_append(w, &ch, 1);
    }
    case 's': {
        const char *s = va_arg(*ap, const char *);
        if (!s)
            return writer_append(w, "(null)", 6);
        size_t len = 0;
        while (s[len] != '\0')
            len++;
        return writer_append(w, s, len);
    }
    case 'd':
    case 'i': {
        const int val = va_arg(*ap, int);
        const uintmax_t mag = val < 0 ? 0u - (uintmax_t)val : (uintmax_t)val;
        char *start = format_unsigned(mag, 10, "0123456789", end);
        if (val < 0)
            *--start = '-';
        return writer_append(w, start, (size_t)(end - start));
    }
    case 'u': {
        const char *start = format_unsigned(va_arg(*ap, unsigned int), 10, "0123456789", end);
        return writer_append(w, start, (size_t)(end - start));
    }
    case 'x': {
        const char *start = format_unsigned(va_arg(*ap, unsigned int), 16, "0123456789abcdef", end);
        return writer_append(w, start, (size_t)(end - start));
    }
    case 'X': {
        const char *start = format_unsigned(va_arg(*ap, unsigned int), 16, "0123456789ABCDEF", end);
        return writer_append(w, start, (size_t)(end - start));
    }
    case 'p': {
        const uintptr_t ptr = (uintptr_t)va_arg(*ap, void *);
        if (ptr == 0)
            return writer_append(w, "(nil)", 5);
        char *start = format_unsigned((uintmax_t)ptr, 16, "0123456789abcdef", end);
        *--start = 'x';
        *--start = '0';
        return writer_append(w, start, (size_t)(end - start));
    }
    default:
        return false;
    }
}

int ft_printf(const char *restrict format, ...)
{
    va_list ap;

    va_start(ap, format);
    const int count = ft_vdprintf(STDOUT_FILENO, format, ap);
    va_end(ap);
    return count;
}

int ft_dprintf(int fd, const char *restrict format, ...)
{
    va_list ap;

    va_start(ap, format);
    const int count = ft_vdprintf(fd, format, ap);
    va_end(ap);
    return count;
}

int ft_vdprintf(int fd, const char *restrict format, va_list ap)
{
    if (!format)
        return -1;

    struct fd_writer w;

    w.fd = fd;
    w.buffered = 0;
    w.written = 0;
    va_list args;
    va_copy(args, ap);

    bool ok = true;
    while (*format != '\0') {
        const char *literal = format;
        while (*format != '\0' && *format != '%')
            format++;
        if (format > literal && !writer_append(&w, literal, (size_t)(format - literal))) {
            ok = false;
            break;
        }
        if (*format == '\0')
            break;
        if (format[1] == '\0' || !emit_spec(&w, &args, format[1])) {
            ok = false;
            break;
        }
        format += 2;
    }

    if (ok && !writer_flush(&w))
        ok = false;
    va_end(args);
    return ok ? w.written : -1;
}
