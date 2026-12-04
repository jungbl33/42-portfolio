[한국어](README.md) · [Overview](../README.en.md)

# ft_printf

42 Gyeongsan Circle 1 project implementing the `%c %s %p %d %i %u %x %X %%` subset of C `printf` over POSIX `write()` without `FILE *` streams, packaged as `libftprintf.a`. The focus was variadic argument handling, stateless buffering, and write-error behavior.

## Key decisions and trade-offs (`submitted/`)

### `ft_vdprintf` core and `va_list` safety

Supporting only `stdout` prevents reuse on `stderr` or other descriptors. As in `musl`'s `vfprintf`, [`ft_vdprintf`](submitted/include/ft_printf.h) acts as the core under `ft_printf` and `ft_dprintf` wrappers. Because consuming a passed `va_list` directly can mutate caller state on some ABIs, `ft_vdprintf` copies it with `va_copy`/`va_end` and reads `%c` as `int` per default promotions.

```c
int ft_printf(const char *__restrict format, ...);
int ft_dprintf(int fd, const char *__restrict format, ...);
int ft_vdprintf(int fd, const char *__restrict format, va_list ap);
```

### Cutting `write()` calls without globals or heap allocation

Calling `write()` per character creates too many syscalls, while a global buffer leaves state across calls and hurts reentrancy. [`ft_printf_io.c`](submitted/src/ft_printf_io.c) collects output in a call-scoped stack buffer (`BUFSIZ`), flushing on newlines and call exit, and writes strings larger than the free buffer space directly without copying. A mixed call across multiple specifiers without `\n` takes `1` `write()` call, and a 16 KiB `%s` call takes `2`. Numbers format on the stack as well, so there are zero heap allocations.

### Simple conversion paths and partial-write limits

- [`ft_printf.c`](submitted/src/ft_printf.c) emits literal text in spans up to the next `%` and merges adjacent `%%` into the span so all paths flow through `io_write`.
- [`ft_printf_fmt.c`](submitted/src/ft_printf_fmt.c) derives lowercase hex from one uppercase digit table using a case bit, and formats signed integers in the negative domain so `INT_MIN` needs no separate branch.
- A bundled `libft` helper [`ft_putnstr_fd`](submitted/libft/src/ftcustom/ft_putnstr_fd.c) loops through short writes and returns `-1` if `write()` fails. Bytes already written cannot be rolled back on mid-call failure, and accumulated return counts guard against `INT_MAX` overflow.

## Takeaways from `code-locality/` comparison

Dropping the bundled `libft` dependency and rebuilding as a single C11 file ([`code-locality/reference/`](code-locality/reference/src/ft_printf.c)) and a 3-file 42-Norm layout ([`code-locality/norm/`](code-locality/norm/Makefile)) improved four areas:

- Fewer `write()` calls on newline output: On a normal newline-terminated call such as `"hello %d %s!\n"`, `submitted/` flushed the buffer first and then wrote `"\n"` separately (`2` syscalls). The comparison copies the newline span into the buffer when it fits and flushes once (`1` syscall).
- Checking `INT_MAX` return overflow before appending and splitting single `write()` calls at `INT_MAX`.
- Printing literal `"%"` directly for `%%` and unifying `%u`, `%x`, `%X`, and `%p` behind one `format_unsigned` helper.
- Returning `-1` consistently for trailing `%`, unsupported specifiers, and write errors.

## Layout and build

- [`submitted/`](submitted/Makefile): original 42 submission (`src/`, `include/`, bundled `libft/`).
- [`code-locality/reference/`](code-locality/reference/Makefile), [`code-locality/norm/`](code-locality/norm/Makefile): standalone `-std=c11 -pedantic-errors` comparisons without `libft`.

```sh
make -C submitted
cc -Wall -Wextra -Werror main.c -L submitted -lftprintf -I submitted/include -o test_submitted

make -C code-locality/reference
cc -std=c11 -Wall -Wextra -Werror -pedantic-errors main.c \
    -L code-locality/reference -lftprintf -I code-locality/reference/include -o test_ref

make -C code-locality/norm
cc -std=c11 -Wall -Wextra -Werror -pedantic-errors main.c \
    -L code-locality/norm -lftprintf -I code-locality/norm/include -o test_norm
```
