[한국어](README.md) · [Overview](../README.en.md)

# Libft

42 Gyeongsan Circle 0 project implementing 43 core C string/memory functions, helper utilities, and singly linked list functions as a static library (`libft.a`). Because later projects depend on it, the focus was drawing clear caller contracts and handling edge cases reliably.

## Key decisions and trade-offs

### Clear contracts over blanket `NULL` checks

Instead of hiding invalid calls behind `if (!s)` checks everywhere, I separated caller responsibilities (`NULL` pointers where unspecified, overlapping `memcpy` buffers) from edge cases the library must handle (`size == 0`, multiplication overflow, `INT_MIN`, searching for `'\0'`, partial allocation failures).

Because `man` pages only define the external contract, I read `glibc`, `musl`, and `libbsd` source code to see how real libraries handle trade-offs inside that contract. Between `glibc`'s architecture-specific assembly/ABI layers and `musl`'s minimal portable C, I aligned this implementation with the latter.

### Edge cases and implementation choices

- `char` vs. `unsigned char`: Because plain `char` can be signed in C, functions that compare or search byte values (`ft_memcmp`, `ft_strncmp`, `ft_memchr`, `ft_strchr`, `ft_strrchr`) convert to `unsigned char` (0 to 255), and `ft_isalpha`, `ft_isdigit`, and `ft_isprint` use `unsigned` subtraction to check ASCII ranges in a single comparison. For plain copy/fill functions (`ft_memset`, `ft_memcpy`, `ft_memmove`), I followed `musl`'s habit of picking the shorter type when behavior is equivalent (`char`), which also made it easier during evaluation (defense) to distinguish where `unsigned` is actually needed from where it is not.
- Overflow and `INT_MIN` edges: `ft_atoi` accumulates in the negative domain so `INT_MIN` never overflows; `ft_calloc` and `ft_substr` check bounds with division and subtraction before multiplying or adding.
- 1-pass vs. 2-pass scans: `ft_strlcpy` and `ft_strlcat` copy first and measure only the leftover tail (1-pass), whereas `ft_strrchr` measures length first and scans backward (2-pass) so matches near the end (like `'/'` or `'.'`) finish early.
- Cleanup on failure and short writes: `ft_split` counts words first to allocate the array once and frees earlier strings on failure; `ft_lstmap` keeps a `tail` pointer for `O(n)` appends and calls `del` on newly created `content` if node allocation fails. [`ft_putstr_fd`](submitted/ft_putstr_fd.c) loops until all bytes are written on short writes, though its `void` signature leaves no way to report write errors to the caller.

## Takeaways from `code-locality/` comparison

Grouping the 43 files into 6 modules ([`code-locality/reference/`](code-locality/reference/include/libft.h)) and 12 42-Norm modules ([`code-locality/norm/`](code-locality/norm/Makefile)) under strict C11 (`-std=c11 -pedantic-errors`) highlighted two things:

- Removing compiler-dependent code and edge UB: [`submitted/ft_memmove.c`](submitted/ft_memmove.c) used `void *` pointer arithmetic and `dest < src` comparisons that fail strict C11 compilation, and [`submitted/ft_substr.c`](submitted/ft_substr.c) still formed `s + start` even when `start >= strlen(s)`. The comparison replaces pointer math with `unsigned char *` and `uintptr_t`, unifies the copy/fill functions (`ft_memset`, `ft_memcpy`, `ft_memmove`) on `unsigned char *`, and guards `s + start` behind `sub_len > 0`.
- Cleaner implementations: Kept the 1-pass `ft_strlcpy`/`ft_strlcat` scans while simplifying `ft_strrchr` (forward 1-pass), `ft_itoa`/`ft_putnbr_fd` (unsigned conversion without an `INT_MIN` branch), and [`ft_lstmap`](code-locality/reference/src/list.c) (double-pointer `tail` without a first-node branch).

## Layout and build

- [`submitted/`](submitted/Makefile): original 42 submission of 43 functions (full API in [`libft.h`](submitted/libft.h)).
- [`code-locality/reference/`](code-locality/reference/Makefile), [`code-locality/norm/`](code-locality/norm/Makefile): 6-module C11 reference and 12-module 42-Norm versions.

```sh
make -C submitted
cc -Wall -Wextra -Werror main.c -L submitted -lft -I submitted -o test_submitted

make -C code-locality/reference
cc -std=c11 -Wall -Wextra -Werror -pedantic-errors main.c \
    -L code-locality/reference -lft -I code-locality/reference/include -o test_ref

make -C code-locality/norm
cc -std=c11 -Wall -Wextra -Werror -pedantic-errors main.c \
    -L code-locality/norm -lft -I code-locality/norm/include -o test_norm
```
