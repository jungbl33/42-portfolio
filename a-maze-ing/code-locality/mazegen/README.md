# mazegen (code-locality)

A maze generator for Python 3.10 or later using only the Python standard
library, refactored for explicit state boundaries and read-only contracts.

The [Blue Oak Model License 1.0.0](https://blueoakcouncil.org/license/1.0.0)
allows reuse, modification, and redistribution. When redistributing, provide
the license text or its official link.

## Usage

```python
from random import Random

from mazegen import EAST_BIT, MazeGenerator

rng = Random(42)
maze = MazeGenerator(25, 17, (0, 0), (24, 16), rng=rng, perfect=False)

print(maze.has_pattern)
print(maze.walls[0][0])
print(maze.entry, maze.exit)
print(maze.path)
print(bool(maze.walls[0][0] & EAST_BIT))
```

## Constructor & parameters

`MazeGenerator(width, height, entry_cell, exit_cell, *, rng, perfect=False)`:

- `width`, `height`: positive integers (`<= 0` raises `ValueError`).
- `entry_cell`, `exit_cell`: distinct `(x, y)` coordinates within bounds and
  not overlapping the centred `42` glyph cells (otherwise raises `ValueError`).
- `rng`: required keyword-only `random.Random` stream consumed in place.
- `perfect`: default `False`; requires `(width - 1) * (height - 1) >= 2`
  so at least two independent loops can exist (otherwise raises `ValueError`).

## Public API

- `walls: tuple[bytes, ...]`: read-only wall bitmasks as `walls[y][x]`.
  **A set bit (`1`) means a wall; a cleared bit (`0`) means a passage**
  (`NORTH_BIT=1`, `EAST_BIT=2`, `SOUTH_BIT=4`, `WEST_BIT=8`).
- `ALL_WALLS = 15`: identifies a fully closed `42` pattern cell.
- `entry`, `exit`: read-only `(x, y)` coordinates, and `Coord` alias.
- `path: tuple[Coord, ...]`: read-only shortest path from `entry` to `exit`.
- `has_pattern: bool`: read-only flag reporting whether the centred `42` pattern was placed.

`MazeGenerator` stores private slots (`__slots__`) exposed only through
read-only `@property` accessors so callers cannot overwrite attributes after
construction.
