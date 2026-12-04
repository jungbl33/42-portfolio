"""Build a maze, then expose read-only walls, endpoints, and path."""

import random
from collections import deque
from typing import TypeAlias

Coord: TypeAlias = tuple[int, int]

# Coordinates are (x, y). During generation, cell = y * width + x.
NORTH_BIT, EAST_BIT, SOUTH_BIT, WEST_BIT = 1, 2, 4, 8
ALL_WALLS = 15
_MIN_LOOPS = 2
# dx, dy, wall here, the same shared wall seen from the neighbour.
_DIRECTIONS = (
    (0, -1, NORTH_BIT, SOUTH_BIT),
    (1, 0, EAST_BIT, WEST_BIT),
    (0, 1, SOUTH_BIT, NORTH_BIT),
    (-1, 0, WEST_BIT, EAST_BIT),
)
_PATTERN_42 = (
    "#...###",
    "#.....#",
    "###.###",
    "..#.#..",
    "..#.###",
)
_PATTERN_WIDTH = len(_PATTERN_42[0])
_PATTERN_HEIGHT = len(_PATTERN_42)


class MazeGenerator:
    """Generate once; expose the completed maze as read-only state."""

    __slots__ = ("_walls", "_entry", "_exit", "_path", "_has_pattern")

    def __init__(
        self,
        width: int,
        height: int,
        entry_cell: Coord,
        exit_cell: Coord,
        *,
        rng: random.Random,
        perfect: bool = False,
    ) -> None:
        """Connect the maze, optionally add loops, and find a shortest path.

        Args:
            width: Positive number of columns.
            height: Positive number of rows.
            entry_cell: In-bounds (x, y) start outside closed 42 cells.
            exit_cell: Different in-bounds (x, y) end outside those cells.
            rng: Caller-owned random stream to consume, not reset or retain.
            perfect: True keeps a tree; False adds loops at dead ends first.
        """
        start, end, pattern = _prepare_request(
            width, height, entry_cell, exit_cell, perfect
        )

        allowed_mask = _build_allowed_mask(width, height, pattern)
        walls = bytearray([ALL_WALLS]) * (width * height)
        _carve_dfs(width, walls, allowed_mask, start, rng)
        if not perfect:
            _braid(width, walls, allowed_mask)

        path = _solve_bfs(width, walls, start, end)
        rows = tuple(
            bytes(walls[row_start:row_start + width])
            for row_start in range(0, len(walls), width)
        )
        self._walls = rows
        self._entry = entry_cell
        self._exit = exit_cell
        self._path = path
        self._has_pattern = bool(pattern)

    @property
    def walls(self) -> tuple[bytes, ...]:
        """Wall bitmasks indexed as walls[y][x] (N=1, E=2, S=4, W=8)."""
        return self._walls

    @property
    def entry(self) -> Coord:
        """Start coordinate as (x, y)."""
        return self._entry

    @property
    def exit(self) -> Coord:
        """Exit coordinate as (x, y)."""
        return self._exit

    @property
    def path(self) -> tuple[Coord, ...]:
        """Shortest entry-to-exit coordinate route."""
        return self._path

    @property
    def has_pattern(self) -> bool:
        """Whether the closed 42 glyph fits within this maze."""
        return self._has_pattern


def _prepare_request(
    width: int,
    height: int,
    entry_cell: Coord,
    exit_cell: Coord,
    perfect: bool,
) -> tuple[int, int, set[int]]:
    """Validate parameters and return flat endpoints and placed 42 cells."""
    if width <= 0 or height <= 0:
        raise ValueError("WIDTH and HEIGHT must be positive")
    for name, (x, y) in (("ENTRY", entry_cell), ("EXIT", exit_cell)):
        if not (0 <= x < width and 0 <= y < height):
            raise ValueError(f"{name} {(x, y)} is outside the maze")
    if entry_cell == exit_cell:
        raise ValueError("ENTRY and EXIT must be different")
    # A full grid's loop capacity is edges - cells + 1, before the glyph.
    if not perfect and (width - 1) * (height - 1) < _MIN_LOOPS:
        raise ValueError(
            f"PERFECT=False needs {_MIN_LOOPS} independent loops"
        )
    start = entry_cell[1] * width + entry_cell[0]
    end = exit_cell[1] * width + exit_cell[0]
    pattern = _pattern_cells(width, height, perfect=perfect)
    if start in pattern or end in pattern:
        raise ValueError(
            "ENTRY and EXIT must not overlap the centred 42 pattern"
        )
    return start, end, pattern


def _flat_directions(width: int) -> tuple[tuple[int, int, int], ...]:
    """Return (cell_offset, wall_bit, neighbor_back_bit) for N/E/S/W."""
    return tuple(
        (dx + dy * width, wall_bit, back_bit)
        for dx, dy, wall_bit, back_bit in _DIRECTIONS
    )


def _pattern_cells(width: int, height: int, *, perfect: bool) -> set[int]:
    """Place the fixed glyph without disconnecting the surrounding grid."""
    if width < _PATTERN_WIDTH + 1 or height < _PATTERN_HEIGHT + 1:
        return set()
    # The tightest fit blocks a corner; non-perfect mazes keep corners open.
    if not perfect and (width, height) == (
        _PATTERN_WIDTH + 1,
        _PATTERN_HEIGHT + 1,
    ):
        return set()
    # Floor division chooses the upper-left placement when centring ties.
    left = (width - _PATTERN_WIDTH) // 2
    top = (height - _PATTERN_HEIGHT) // 2
    return {
        (top + y) * width + left + x
        for y, row in enumerate(_PATTERN_42)
        for x, mark in enumerate(row)
        if mark == "#"
    }


def _build_allowed_mask(
    width: int, height: int, pattern: set[int]
) -> bytearray:
    """Compute per-cell openable wall bits excluding borders and glyph."""
    allowed_mask = bytearray([ALL_WALLS]) * (width * height)
    for x in range(width):
        allowed_mask[x] &= ~NORTH_BIT
        allowed_mask[(height - 1) * width + x] &= ~SOUTH_BIT
    for y in range(height):
        allowed_mask[y * width] &= ~WEST_BIT
        allowed_mask[(y + 1) * width - 1] &= ~EAST_BIT
    # Border exclusions keep every pattern neighbour inside bounds.
    dirs = _flat_directions(width)
    for cell in pattern:
        for offset, wall_bit, back_bit in dirs:
            if allowed_mask[cell] & wall_bit:
                allowed_mask[cell + offset] &= ~back_bit
        allowed_mask[cell] = 0
    return allowed_mask


def _carve_dfs(
    width: int,
    walls: bytearray,
    allowed_mask: bytearray,
    start: int,
    rng: random.Random,
) -> None:
    """Open a spanning tree in walls in place, consuming rng."""
    dirs = _flat_directions(width)
    stack = [start]
    while stack:
        cell = stack[-1]
        # Unvisited cells keep ALL_WALLS; allowed_mask excludes glyph cells.
        unvisited = [
            (cell + offset, wall_bit, back_bit)
            for offset, wall_bit, back_bit in dirs
            if allowed_mask[cell] & wall_bit
            and walls[cell + offset] == ALL_WALLS
        ]
        if not unvisited:
            stack.pop()
            continue
        neighbor, wall_bit, back_bit = rng.choice(unvisited)
        walls[cell] &= ~wall_bit
        walls[neighbor] &= ~back_bit
        stack.append(neighbor)


def _braid(
    width: int,
    walls: bytearray,
    allowed_mask: bytearray,
) -> None:
    """Add passages at dead ends, then ensure at least two loops."""
    dirs = _flat_directions(width)
    loops_added = 0

    # DFS + row-major N/E/S/W braiding prevents open 3x3 areas.
    for cell in range(len(walls)):
        if walls[cell].bit_count() != 3:  # Dead end has 3 closed walls
            continue
        choices = allowed_mask[cell] & walls[cell]
        for offset, wall_bit, back_bit in dirs:
            if choices & wall_bit:
                walls[cell] &= ~wall_bit
                walls[cell + offset] &= ~back_bit
                loops_added += 1
                break

    if loops_added >= _MIN_LOOPS:
        return
    for cell, mask in enumerate(allowed_mask):
        choices = mask & walls[cell]
        # East and south cover each shared wall once.
        for offset, wall_bit, back_bit in dirs[1:3]:
            if choices & wall_bit:
                walls[cell] &= ~wall_bit
                walls[cell + offset] &= ~back_bit
                loops_added += 1
                if loops_added == _MIN_LOOPS:
                    return


def _solve_bfs(
    width: int, walls: bytearray, start: int, end: int
) -> tuple[Coord, ...]:
    """Find a shortest path by BFS without changing the maze."""
    parent = [-1] * len(walls)
    parent[start] = start
    queue = deque([start])
    dirs = _flat_directions(width)
    while parent[end] < 0:
        if not queue:
            raise RuntimeError("maze is disconnected")
        cell = queue.popleft()
        cell_walls = walls[cell]
        for offset, wall_bit, _ in dirs:
            neighbor = cell + offset
            # Closed border walls ensure neighbor stays in bounds.
            if not cell_walls & wall_bit and parent[neighbor] < 0:
                parent[neighbor] = cell
                queue.append(neighbor)

    route = [end]
    while route[-1] != start:
        route.append(parent[route[-1]])
    return tuple((cell % width, cell // width) for cell in reversed(route))
