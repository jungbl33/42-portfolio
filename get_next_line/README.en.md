[한국어](README.md) · [Overview](../README.en.md)

# get_next_line

42 Gyeongsan Circle 1 project returning one newline-delimited (`\n`) line per call from a `read()` stream split by `BUFFER_SIZE`. Because unread bytes must persist between calls, the project focuses on buffer lifetime and the real cost of copying and allocation.

## Data structure choice and what `strace` disproved

I compared three ways to accumulate data: repeated `ft_strjoin`, a chunk linked list, and a doubling dynamic array (`t_vector`). `ft_strjoin` was ruled out because copying the whole prefix on every `read()` scales quadratically on long lines.

Between a linked list and `t_vector`, I assumed `malloc` would carry heavy syscall overhead and chose `t_vector` to reduce allocation counts. Running `strace` afterward showed that Linux `glibc` (`ptmalloc2`) pools memory in user space so `brk` ran only a few times, while `read()` dominated syscall time. The initial assumption was wrong: actual speed depended much more on user-space copying and buffer reuse.

## Key implementation choices (`submitted/`)

- Avoiding rescans and extra blocking ([`get_next_line.h`](submitted/get_next_line.h), [`get_next_line.c`](submitted/get_next_line.c)): `static t_vector` tracks how far `\n` was already scanned (`scanned`) so new reads never rescan old bytes, and checks for `\n` before calling `read()` so pipes or `stdin` do not block unnecessarily.
- Releasing memory after long lines (`vec_keep_tail`): To avoid holding a huge buffer after one long line, `submitted/` frees the buffer once fully consumed and copies any remaining bytes into a fresh `BUFFER_SIZE` buffer.
- Cleanup and limits: `vec_set` unifies freeing and updating fields, and frees an already-built return line if `vec_keep_tail` fails. Callers `free` returned lines; EOF, read errors, and allocation failures all clear internal state and return `NULL`, so return values alone cannot distinguish EOF from errors.

## Takeaways from `code-locality/` comparison and measurements

Comparing `submitted/` (`t_vector` + `vec_keep_tail`) against [`code-locality/reference/`](code-locality/reference/get_next_line.c) (a fixed `static` buffer with a moving cursor that leaves cached data intact on invalid `fd < 0` calls, plus multi-fd [`bonus/`](code-locality/reference/bonus/get_next_line_bonus.c)) on syscalls, copied bytes, and runtime (Linux `glibc`, `-O2` median):

| Input (size) | `BUFFER_SIZE` | `read()` (same) | `brk` (sub / ref) | Copied bytes (sub / ref) | Runtime `-O2` (sub / ref) |
| --- | ---: | ---: | --- | --- | --- |
| 10,000 × 8 B lines (80 KB) | 42 | 1,906 | 3 / 3 | 286 KB / 86 KB | 2.39 ms / 1.56 ms |
| 10,000 × 8 B lines (80 KB) | 8,192 | 11 | 3 / 3 | 40.2 MB / 80 KB | 1.46 ms / 0.41 ms |
| 10,000 × 8 B lines (80 KB) | 65,536 | 3 | 3 / 3 | 281.6 MB / 80 KB | 7.45 ms / 0.40 ms |
| 16 × 16 KiB lines (256 KiB) | 42 | 6,243 | 3 / 3 | 603 KB / 606 KB | 4.51 ms / 4.63 ms |
| 64 × 64 KiB lines (4 MiB) | 8,192 | 513 | 131 / 4 | 7.86 MB / 7.86 MB | 5.87 ms / 4.08 ms |

- Why raising `BUFFER_SIZE` slowed `submitted/` down: On 80 KB of short lines at `BUFFER_SIZE=65,536`, `read()` drops to 3 calls, yet `vec_keep_tail` copies the remaining chunk on every line (`281.6 MB` copied, over 3,500x the file size). That makes `submitted/` over 18x slower at `-O2` (`7.45 ms` vs. `0.40 ms`), and `486 ms` vs. `0.40 ms` at unoptimized `-O0`.
- Small-buffer vs. large-buffer bottlenecks: At `BUFFER_SIZE=42` on 16 KiB lines, `read()` runs 6,243 times and both versions take almost the same time (`4.51 ms` vs. `4.63 ms`). Small buffers are syscall-bound; large buffers expose buffer-reuse cost.
- `brk` oscillation on long lines: On 64 lines of 64 KiB, `read()` and copied bytes are identical, yet `submitted/` triggers `131` `brk` syscalls vs. `4`. Holding both `vec.buf` and the `ft_strndup` return buffer on the heap at once causes glibc to grow and shrink the heap break on every line, whereas keeping the read cache in static storage avoids that oscillation.

## Layout and build

- [`submitted/`](submitted/get_next_line.c): original 42 submission (`get_next_line.c`, `get_next_line.h`, `get_next_line_utils.c`).
- [`code-locality/reference/`](code-locality/reference/get_next_line.c), [`code-locality/norm/`](code-locality/norm/get_next_line.c): fixed static-buffer comparisons with multi-fd [`bonus/`](code-locality/norm/bonus/get_next_line_bonus.c).

```sh
cc -Wall -Wextra -Werror -DBUFFER_SIZE=42 -I submitted \
    submitted/get_next_line.c submitted/get_next_line_utils.c main.c -o gnl_submitted

cc -std=c11 -Wall -Wextra -Werror -pedantic-errors -DBUFFER_SIZE=42 \
    -I code-locality/reference code-locality/reference/get_next_line.c main.c -o gnl_ref

cc -std=c11 -Wall -Wextra -Werror -pedantic-errors -DBUFFER_SIZE=42 \
    -I code-locality/norm code-locality/norm/get_next_line.c main.c -o gnl_norm
```
