[한국어](README.md) · [Overview](../README.en.md)

# A-Maze-ing

42 Gyeongsan Circle 2 Python team project that reads a config file, generates a maze, saves its hexadecimal wall layout and shortest path, and renders it in a MiniLibX window. `hyunlee` owned the maze generator and solver package ([`submitted/mazegen/`](submitted/mazegen/generator.py)), while `jungblee` owned config parsing, file output, MiniLibX rendering ([`submitted/a_maze_ing.py`](submitted/a_maze_ing.py)), and packaging. The focus was keeping the generator reusable outside the GUI app and safely managing native graphics resources and exceptions from Python.

## Key decisions and trade-offs (`submitted/`)

### Keeping the generator reusable outside the GUI app

Mixing config files or Linux graphics code into the generator would break standalone reuse. [`mazegen`](submitted/mazegen/README.md) therefore uses only the Python standard library for maze generation (iterative DFS, optional loops, centered `42` pattern) and BFS shortest paths, while `a_maze_ing.py` handles config parsing, file output, size warnings, and window controls (`R`/`P`/`C`/`Escape`).

In [`pyproject.toml`](submitted/pyproject.toml), `mazegen` has no runtime dependencies while `flake8`, `mypy`, and the MiniLibX wheel stay in the `dev` group (with type stubs under [`typings/mlx/`](submitted/typings/mlx/mlx.pyi) configured in `[tool.mypy]`), so `mazegen` builds as a standalone wheel. Passing a caller-owned `random.Random` instance lets `a_maze_ing.py` create one seeded generator per session so pressing `R` produces new mazes in sequence instead of repeating the first one.

### Choosing graph algorithms for maze generation and solving

- Spanning tree (iterative DFS vs. recursive DFS, Kruskal, and Prim): To connect every walkable cell into a spanning tree, we chose iterative randomized DFS with an explicit stack over recursive DFS, randomized Kruskal, and Prim. Recursive DFS risks Python's recursion limit on `100x100`+ grids, while Kruskal requires enumerating and shuffling every candidate edge plus a union-find structure; switching the base tree to Kruskal or Prim changes corridor shape without improving compliance with the task requirements. Iterative DFS works directly on the flat `bytearray` wall grid, using all-walls-closed (`15`) as its unvisited marker without a separate visited set, and finishes in `O(V + E)` time and `O(V)` memory. In `PERFECT=True` mode, a tree has no cycles, so open `3x3` areas are impossible by construction.
- Adding loops without open `3x3` areas (`PERFECT=False`): Non-perfect mode must remove openable dead ends and create at least two independent loops while forbidding any fully open `3x3` area. Rather than pre-reserving closed walls or checking and rolling back `3x3` areas on each edit, `mazegen` scans cells row by row (top to bottom, left to right), opens the first allowed `N/E/S/W` wall on each remaining dead end (three walls), and only if fewer than two loops were added opens remaining east/south walls up to two. Because non-tree edges in an undirected DFS tree never connect distinct child branches, DFS combined with this exact scan and direction order prevents open `3x3` areas without runtime room checks (and the fallback stops at two loops, whereas an open `3x3` needs four). The trade-off is coupling that guarantee to DFS and this exact order, so switching to Kruskal or changing the braiding order requires re-verifying the `3x3` condition.
- Shortest path (BFS): Every passage has unit weight `1`, so there is no need for a priority queue as in Dijkstra or A*. A single BFS over the final wall grid finds a shortest path in `O(V + E)` time and stores it on `MazeGenerator.path` so file output and rendering always share the same route.

### Choosing a license for the reusable package

For `mazegen`, we chose the [Blue Oak Model License 1.0.0](submitted/LICENSE.md) instead of defaulting to MIT. MIT is simple but has no explicit patent grant, while Apache-2.0 adds a patent clause at the cost of extra redistribution duties such as marking modified files. Blue Oak keeps the text short and readable, includes an explicit patent grant within contributors' authority, and only asks redistributors to pass along the license text or link, with a 30-day cure period for accidental omissions. It has less name recognition than MIT, which we accepted in favor of easy reuse; the bundled MiniLibX wheel stays out of `mazegen` and keeps its original MIT license ([`third_party/mlx/LICENSE.md`](submitted/third_party/mlx/LICENSE.md)).

### MiniLibX rendering and native resource safety

- Tile preprocessing and background caching: Drawing each tile through MLX on every frame or redrawing every wall whenever path display (`P`) toggles wastes work. [`submitted/a_maze_ing.py`](submitted/a_maze_ing.py) loads the eight PNG tiles once at startup, strips transparent margins and row padding into compact pixel spans, and immediately frees the temporary MLX images. The static wall layer is cached in `self.background` so toggling `P` copies those bytes and redraws only overlays, clearing the cache only on color change (`C`) or regeneration (`R`).
- Memory lifetime and display sync: Freeing an MLX image while a `memoryview` still points at its buffer is unsafe, so `memoryview` objects are always released before destroying the image, window, and MLX handle in order. Calling `mlx_sync` right after displaying a frame waits for the GPU to finish reading before the next event edits pixels, new mazes replace the screen only after the output file saves cleanly, and callbacks catch Python exceptions before returning to C.

## Takeaways from `code-locality/` comparison

Refactoring into [`code-locality/`](code-locality/a_maze_ing.py) with identical maze, path, and hex output highlighted three weak spots in `submitted/` and removed every `# noqa` suppression:

- Broad `except Exception` in C callbacks: Catching every `Exception` inside `draw` and `key` kept exceptions out of C, but mixed real bugs with file or display errors. The comparison logs only expected `DisplayError` and `OSError` failures to `stderr`, while storing unexpected exceptions and re-raising them as soon as `mlx_loop` exits.
- Replacing `hasattr` teardown with `ExitStack`: `submitted/` checked attributes one by one with `hasattr` in `Window.close` to clean up partial setup failures. Scoping resource acquisition and the event loop inside [`run_window`](code-locality/a_maze_ing.py) with `ExitStack` ensures handles unwind in reverse order on both setup errors and normal exit, with no closed-session `None` checks needed in callbacks.
- Tightening boundaries and dropping internal coupling: [`parse_config`](code-locality/a_maze_ing.py) now returns a frozen `MazeConfig` dataclass instead of a raw dictionary, keeping validation in one place. `submitted/a_maze_ing.py` also checked whether the `42` pattern fit by scanning `walls` for cells closed on all four sides (`15`), relying on an internal generator detail; [`MazeGenerator`](code-locality/mazegen/generator.py) now enforces read-only attributes (`__slots__` and `@property`) and exposes `has_pattern` directly to break that coupling.

## Layout and execution

- [`submitted/`](submitted/a_maze_ing.py): original 42 submission, PNG assets ([`assets/`](submitted/assets/wall-0.png)), `mypy` stubs ([`typings/mlx/`](submitted/typings/mlx/__init__.pyi)), Ubuntu MiniLibX 2.2 wheel ([`third_party/mlx/`](submitted/third_party/mlx/README.md)), [`mazegen-1.0.0-py3-none-any.whl`](submitted/mazegen-1.0.0-py3-none-any.whl).
- [`code-locality/`](code-locality/Makefile): comparison (`a_maze_ing.py`, `mazegen/`); references wheel, stubs, and PNG assets from `../submitted/`.

```sh
# Original 42 submission (Linux x86-64 + X11/XWayland + Vulkan + uv)
make -C submitted install && make -C submitted run
make -C submitted lint && make -C submitted lint-strict

# code-locality comparison
make -C code-locality install && make -C code-locality run
make -C code-locality lint && make -C code-locality lint-strict
```

To use `mazegen` directly without MiniLibX or configuration files:

```python
from random import Random
from mazegen import MazeGenerator

maze = MazeGenerator(25, 17, (0, 0), (24, 16), rng=Random(42), perfect=False)
print(maze.entry, maze.exit, len(maze.path))
```
