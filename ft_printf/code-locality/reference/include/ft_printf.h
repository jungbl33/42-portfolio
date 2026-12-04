#ifndef FT_PRINTF_H
#define FT_PRINTF_H

#include <stdarg.h>

int ft_printf(const char *restrict format, ...);
int ft_dprintf(int fd, const char *restrict format, ...);
int ft_vdprintf(int fd, const char *restrict format, va_list ap);

#endif
