[한국어](README.md) · [Overview](../README.en.md)

# push_swap

42 Gyeongsan Circle 1 team project (`jungblee, sumpark`) sorting unique integers in ascending order without random array access, using only two stacks (`a`, `b`) and eleven operations (`sa sb ss pa pb ra rb rr rra rrb rrr`). The main goal is minimizing output operation count rather than raw CPU time; `--adaptive` selects a strategy from how scrambled the input is (`disorder`), alongside `--simple`, `--medium`, `--complex`, and `--bench`.

## Key decisions and trade-offs (`submitted/`)

### Picking a strategy from input disorder and small inputs

Sorting depends only on relative order, so [`rank.c`](submitted/src/rank.c) first compresses values to `0..n-1`. Running a heavy multi-pass sort on nearly sorted input or a quadratic strategy on random input wastes operations, so [`disorder.c`](submitted/src/disorder.c) computes the inversion ratio (`disorder`) in `O(n log n)` with a Fenwick tree and [`adaptive.c`](submitted/src/adaptive.c) chooses the strategy. For `n <= 5`, bounded-depth search ([`exact.c`](submitted/src/sort/exact.c)) finds the true shortest sequence instead of using heuristics, and already cyclically sorted inputs simply rotate `0` to the top in the shorter direction.

| Mode | Flag | `--bench` label | Method | `n=100` / `n=500` ops (random seed 42) |
| --- | --- | --- | --- | ---: |
| Simple | `--simple` | `O(n²)` | Move the nearer of remaining min/max to either end of `b`, then restore | 1,218 / 21,999 |
| Medium | `--medium` | `O(n√n)` | Keep a cyclic LIS on `a` and reinsert the cheapest-rotation element next | 529 / 5,135 |
| Complex | `--complex` | `O(n log n)` | Pick the shortest-count radix in `2..11` for dual-end ping-pong radix sort | 695 / 4,300 |
| Adaptive | `--adaptive` (default) | Selected by disorder | Simple if `< 20%`, Medium if `< 50%`, otherwise Complex | 695 (50.55%) / 5,135 (49.05%) |

### Strategies and data structures under two-stack limits

- Simple ([`simple.c`](submitted/src/sort/simple.c)): Chasing only the minimum causes long rotations when it sits near the bottom. Comparing distance to both the remaining minimum and maximum and placing them at the top or bottom of `b` cuts wasted rotations.
- Medium ([`medium.c`](submitted/src/sort/medium/medium.c), [`reinsert.c`](submitted/src/sort/medium/reinsert.c)): Keeps a `0`-anchored cyclic longest increasing subsequence (LIS) on `a`, pushes the rest to `b`, and repeatedly inserts whichever element minimizes total rotations when shared rotations (`rr`, `rrr`) are accounted for.
- Complex ([`complex.c`](submitted/src/sort/complex/complex.c), [`radix.c`](submitted/src/sort/complex/radix.c)): Binary radix (`base=2`) takes too many passes on two stacks. Testing bases `2..11` while sending two digit values per pass to the top and bottom of the target stack and alternating `a` and `b` cuts operation counts by roughly 40% over `base=2` (`1,116` down to `695` at `n=100`, `7,216` down to `4,300` at `n=500`). Dual-end placement scrambles the final order, but the final permutation depends only on element count and base, not the initial input. Running once on `0..n-1` (`eval_base`) therefore yields both the best base and the inverse map (`codes`) needed to restore ascending order.
- Single-arena stacks and log-before-mutate ([`stack.c`](submitted/src/stack/stack.c), [`op.c`](submitted/src/op/op.c)): Instead of calling `malloc` per node, one contiguous array backs the circular doubly linked lists so rotations and pushes are `O(1)` pointer updates freed in one call. Recording each operation in the log before mutating the stacks ensures an allocation failure never leaves recorded output out of sync with stack state.

## Takeaways from `code-locality/` comparison and measurements

Rebuilding into [`code-locality/reference/`](code-locality/reference/main.c) (3 C11 files) and [`code-locality/norm/`](code-locality/norm/src/main.c) (42 Norm) with identical operation sequences and `--bench` output, then comparing `write()` counts, heap allocations, and median runtime on default `Makefile` builds:

| Input and strategy | Ops | `write()` (sub / ref) | `malloc`/`calloc` (sub / ref) | Runtime (sub / ref) |
| --- | ---: | --- | --- | --- |
| `n=5` worst case (`3 2 1 0 4`) | 8 | 8 / 1 | 26,335 / 5 | 5.8 ms / 4.6 ms |
| `n=500` (`--medium`) | 5,135 | 5,135 / 3 | 13 / 17 | 42.9 ms / 4.1 ms |
| `n=500` (`--complex`) | 4,300 | 4,300 / 2 | 103 / 17 | 6.1 ms / 3.4 ms |
| `n=5,000` (`--complex`) | 60,875 | 60,875 / 23 | 141 / 24 | 77.2 ms / 29.1 ms |

- Hidden inefficiencies (`O(n^2)` duplicate checks and search allocations): `submitted/` already sorted values in `O(n log n)` for rank compression yet still ran an `O(n^2)` duplicate scan in [`input.c`](submitted/src/input.c). [`exact.c`](submitted/src/sort/exact.c) also allocated a temporary log at every DFS step (`26,335` heap allocations for five numbers), and radix base selection built full logs just to count ops. Checking adjacent sorted elements for duplicates, using stack arrays for `n <= 5`, and running trial passes without logs or identity arrays dropped `n=5` allocations to `5`.
- Output buffering and minimal bundled `libft`: [`log.c`](submitted/src/op/log.c) called `write()` once per line, issuing `60,875` syscalls at `n=5,000`. Batching output in a stack buffer cut `write()` calls to `23` and reduced runtime from `77.2 ms` to `29.1 ms`. The bundled `libft` was also trimmed from 58 copied files down to 9 files containing only the C11 helpers and `ft_dprintf` actually used ([`code-locality/libft/`](code-locality/libft/Makefile)).
- Circular array with binary search and lower-bound pruning (`n=500 --medium`): Switching from linked nodes to a flat circular array ([`plan.c`](code-locality/reference/plan.c)) initially made `n=500 --medium` slower than `submitted/` because the inner loop evaluated `%` on every read. Removing modulo from `stack_at`, binary-searching (`O(log |a|)`) the already cyclically sorted `a` stack, and skipping `b` candidates whose own rotation distance already exceeds the current best kept identical output ops while cutting runtime to `4.1 ms`, over 10x faster than `submitted/` (`42.9 ms`).

## Layout and execution

- [`submitted/`](submitted/Makefile): original 42 submission (`src/`, `include/`, bundled `libft/`).
- [`code-locality/reference/`](code-locality/reference/Makefile), [`code-locality/norm/`](code-locality/norm/Makefile), [`code-locality/libft/`](code-locality/libft/Makefile): `-std=c11 -pedantic-errors` comparisons and bundled `libft`.

```sh
make -C submitted
./submitted/push_swap --adaptive --bench 40 -10 7 0

make -C code-locality/reference
./code-locality/reference/push_swap --medium --bench 6 2 5 1 7 0 4 3

make -C code-locality/norm
./code-locality/norm/push_swap --medium --bench 6 2 5 1 7 0 4 3
```

Options must precede integer arguments, and strategy flags and `--bench` may each appear at most once.
