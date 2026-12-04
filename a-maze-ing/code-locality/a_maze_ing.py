"""Read a maze request, generate and save it, then open the MLX window."""

from collections.abc import Callable
from contextlib import ExitStack
from dataclasses import dataclass
from itertools import pairwise
from pathlib import Path
from random import Random
import sys
from typing import Literal

from mlx import Mlx

from mazegen import (
    ALL_WALLS,
    Coord,
    MazeGenerator,
    NORTH_BIT,
    WEST_BIT,
)

KEY_ESC = 0xFF1B
_CELL_PX = 16
_X11_CLOSE_EVENT: Literal[33] = 33
_REQUIRED_KEYS = frozenset(
    {"WIDTH", "HEIGHT", "ENTRY", "EXIT", "OUTPUT_FILE", "PERFECT"}
)
_ALLOWED_KEYS = _REQUIRED_KEYS | {"SEED"}
_MOVES = {(0, -1): "N", (1, 0): "E", (0, 1): "S", (-1, 0): "W"}
_WALL_TILES = ("wall-0.png", "wall-1.png")
_ASSETS = (
    *_WALL_TILES,
    "open-n.png",
    "open-w.png",
    "pattern.png",
    "path.png",
    "entry.png",
    "exit.png",
)


class DisplayError(Exception):
    """Operating failure from MLX initialization, assets, or window setup."""


@dataclass(frozen=True, slots=True)
class MazeConfig:
    """Parsed KEY=VALUE configuration for one maze session."""

    width: int
    height: int
    entry: Coord
    exit: Coord
    output_file: Path
    perfect: bool
    seed: int | None


def main(arguments: list[str]) -> int:
    """Parse config, generate and save the initial maze, and run the window."""
    if len(arguments) != 1:
        print("Usage: python3 a_maze_ing.py <config_file>", file=sys.stderr)
        return 1

    try:
        raw_text = Path(arguments[0]).read_text(encoding="utf-8")
        config = parse_config(raw_text)
    except (OSError, ValueError) as error:
        message = str(error) or type(error).__name__
        print(f"Error: {arguments[0]}: {message}", file=sys.stderr)
        return 1

    try:
        # Seed once per session; R continues the stream instead of resetting.
        rng = Random(config.seed)

        def generate_and_save() -> MazeGenerator:
            maze = MazeGenerator(
                config.width,
                config.height,
                config.entry,
                config.exit,
                rng=rng,
                perfect=config.perfect,
            )
            # Write before returning so failed saves keep the current view.
            config.output_file.write_text(encode_maze(maze), encoding="utf-8")
            return maze

        maze = generate_and_save()
        if not maze.has_pattern:
            print("Error: maze is too small for 42", file=sys.stderr)
        return run_window(maze, generate_and_save)
    except (OSError, ValueError, DisplayError) as error:
        message = str(error) or type(error).__name__
        print(f"Error: {message}", file=sys.stderr)
        return 1


def _parse_int(name: str, raw: str) -> int:
    """Parse an integer config field while preserving key context."""
    try:
        return int(raw)
    except ValueError as error:
        raise ValueError(f"{name} must be an integer: {raw!r}") from error


def _parse_coord(name: str, raw: str) -> Coord:
    """Parse an 'x,y' coordinate string into a two-integer tuple."""
    parts = raw.split(",")
    if len(parts) != 2:
        raise ValueError(f"{name} must be 'x,y'")
    return _parse_int(name, parts[0]), _parse_int(name, parts[1])


def parse_config(text: str) -> MazeConfig:
    """Parse and validate KEY=VALUE lines at the application boundary."""
    raw: dict[str, str] = {}
    for line_num, raw_line in enumerate(text.splitlines(), 1):
        line = raw_line.strip()
        if not line or line.startswith("#"):
            continue
        if "=" not in line:
            raise ValueError(f"line {line_num}: missing '=' delimiter")
        key, value = line.split("=", 1)
        key = key.strip()
        if key not in _ALLOWED_KEYS:
            raise ValueError(f"line {line_num}: invalid key {key!r}")
        raw[key] = value.strip()

    missing = sorted(_REQUIRED_KEYS - raw.keys())
    if missing:
        raise ValueError(f"missing config key {missing[0]!r}")
    if raw["PERFECT"] not in ("True", "False"):
        raise ValueError("PERFECT must be True or False")
    if not raw["OUTPUT_FILE"]:
        raise ValueError("OUTPUT_FILE must not be empty")

    return MazeConfig(
        width=_parse_int("WIDTH", raw["WIDTH"]),
        height=_parse_int("HEIGHT", raw["HEIGHT"]),
        entry=_parse_coord("ENTRY", raw["ENTRY"]),
        exit=_parse_coord("EXIT", raw["EXIT"]),
        output_file=Path(raw["OUTPUT_FILE"]),
        perfect=raw["PERFECT"] == "True",
        seed=_parse_int("SEED", raw["SEED"]) if "SEED" in raw else None,
    )


def encode_maze(maze: MazeGenerator) -> str:
    """Return subject-format hex rows, endpoints, and NESW solution moves."""
    wall_rows = ["".join(f"{wall:X}" for wall in row) for row in maze.walls]
    moves = "".join(
        _MOVES[next_x - x, next_y - y]
        for (x, y), (next_x, next_y) in pairwise(maze.path)
    )
    return "\n".join(
        [
            *wall_rows,
            "",
            f"{maze.entry[0]},{maze.entry[1]}",
            f"{maze.exit[0]},{maze.exit[1]}",
            moves,
            "",
        ]
    )


def _opaque_spans(
    pixels: memoryview,
    width: int,
    height: int,
    size_line: int,
    pixel_format: int,
) -> list[tuple[int, int, bytes]]:
    """Extract non-transparent horizontal byte spans from an MLX image."""
    # BGRA for format 0, ARGB for format 1.
    alpha_offset = 3 if pixel_format == 0 else 0
    spans: list[tuple[int, int, bytes]] = []
    for y in range(height):
        row_start = y * size_line
        row_end = row_start + width * 4
        row = bytes(pixels[row_start:row_end])
        # Alpha is 0/255, with at most one opaque run per row.
        alpha = row[alpha_offset::4]
        left = alpha.find(b"\xff")
        if left == -1:
            continue
        byte_start = left * 4
        byte_end = (alpha.rfind(b"\xff") + 1) * 4
        spans.append((left, y, row[byte_start:byte_end]))
    return spans


def _load_tiles(
    mlx: Mlx, mlx_ptr: int
) -> dict[str, list[tuple[int, int, bytes]]]:
    """Copy PNG opaque row runs and destroy each temporary native image."""
    base = Path(__file__).resolve().parent
    assets_dir = base / "assets"
    if not assets_dir.is_dir():
        assets_dir = base.parent / "submitted" / "assets"
    tiles: dict[str, list[tuple[int, int, bytes]]] = {}
    for name in _ASSETS:
        image, width, height = mlx.mlx_png_file_to_image(
            mlx_ptr, str(assets_dir / name)
        )
        if image is None:
            raise DisplayError(f"cannot load asset {name}")
        try:
            pixels, _, size_line, pixel_format = mlx.mlx_get_data_addr(image)
            with pixels:
                tiles[name] = _opaque_spans(
                    pixels, width, height, size_line, pixel_format
                )
        finally:
            mlx.mlx_destroy_image(mlx_ptr, image)
    return tiles


def run_window(
    initial: MazeGenerator,
    regenerate: Callable[[], MazeGenerator],
) -> int:
    """Open an MLX window, run its event loop, and unwind resources on exit."""
    mlx = Mlx()
    with ExitStack() as cleanup:
        mlx_ptr = mlx.mlx_init()
        if mlx_ptr is None:
            raise DisplayError("mlx_init failed")
        cleanup.callback(mlx.mlx_release, mlx_ptr)

        # Include the 2px outer wall beyond the last row and column.
        win_w = len(initial.walls[0]) * _CELL_PX + 2
        win_h = len(initial.walls) * _CELL_PX + 2
        win_ptr = mlx.mlx_new_window(mlx_ptr, win_w, win_h, "A-Maze-ing")
        if win_ptr is None:
            raise DisplayError("mlx_new_window failed")
        cleanup.callback(mlx.mlx_destroy_window, mlx_ptr, win_ptr)

        tiles = _load_tiles(mlx, mlx_ptr)
        frame_ptr = mlx.mlx_new_image(mlx_ptr, win_w, win_h)
        if frame_ptr is None:
            raise DisplayError("mlx_new_image failed")
        cleanup.callback(mlx.mlx_destroy_image, mlx_ptr, frame_ptr)

        pixels, _, size_line, _ = mlx.mlx_get_data_addr(frame_ptr)
        cleanup.callback(pixels.release)

        window = _Window(
            initial,
            regenerate,
            mlx=mlx,
            mlx_ptr=mlx_ptr,
            win_ptr=win_ptr,
            frame_ptr=frame_ptr,
            pixels=pixels,
            size_line=size_line,
            tiles=tiles,
        )
        mlx.mlx_key_hook(win_ptr, window.key, None)
        mlx.mlx_expose_hook(win_ptr, window.draw, None)
        mlx.mlx_hook(win_ptr, _X11_CLOSE_EVENT, 0, mlx.mlx_loop_exit, mlx_ptr)
        if window.draw():
            mlx.mlx_loop(mlx_ptr)
        if window.callback_error is not None:
            raise window.callback_error
        return 1 if window.render_failed else 0


class _Window:
    """Hold live MLX handles and interactive state during run_window()."""

    def __init__(
        self,
        initial: MazeGenerator,
        regenerate: Callable[[], MazeGenerator],
        *,
        mlx: Mlx,
        mlx_ptr: int,
        win_ptr: int,
        frame_ptr: int,
        pixels: memoryview,
        size_line: int,
        tiles: dict[str, list[tuple[int, int, bytes]]],
    ) -> None:
        self._maze = initial
        self._regenerate = regenerate
        self._mlx = mlx
        self._mlx_ptr = mlx_ptr
        self._win_ptr = win_ptr
        self._frame_ptr = frame_ptr
        self._pixels = pixels
        self._size_line = size_line
        self._tiles = tiles
        self._path_visible = True
        self._wall_tile_index = 0
        self._background: bytes | None = None
        self.render_failed = False
        self.callback_error: Exception | None = None

    def _draw_tile(self, name: str, pixel_x: int, pixel_y: int) -> None:
        """Copy opaque pixel rows for a tile into the frame buffer."""
        for tile_x, tile_y, segment in self._tiles[name]:
            offset = (pixel_y + tile_y) * self._size_line + (
                pixel_x + tile_x
            ) * 4
            end = offset + len(segment)
            self._pixels[offset:end] = segment

    def _render_frame(self) -> None:
        """Populate cached wall layer and overlay path, entry, and exit."""
        if self._background is None:
            wall_tile = _WALL_TILES[self._wall_tile_index]
            for y, row in enumerate(self._maze.walls):
                for x, walls in enumerate(row):
                    px, py = x * _CELL_PX, y * _CELL_PX
                    self._draw_tile(wall_tile, px, py)
                    if walls == ALL_WALLS:
                        self._draw_tile("pattern.png", px, py)
                    # Above and left neighbours are already painted.
                    if not walls & NORTH_BIT:
                        self._draw_tile("open-n.png", px, py)
                    if not walls & WEST_BIT:
                        self._draw_tile("open-w.png", px, py)
            # Cache walls without markers so hiding path erases prior pixels.
            self._background = bytes(self._pixels)
        else:
            self._pixels[:] = self._background

        if self._path_visible:
            for x, y in self._maze.path:
                self._draw_tile("path.png", x * _CELL_PX, y * _CELL_PX)
        x, y = self._maze.entry
        self._draw_tile("entry.png", x * _CELL_PX, y * _CELL_PX)
        x, y = self._maze.exit
        self._draw_tile("exit.png", x * _CELL_PX, y * _CELL_PX)

    def draw(self, _state: object | None = None) -> bool:
        """Draw and present the maze frame inside C callback boundaries."""
        try:
            self._render_frame()
            self._mlx.mlx_put_image_to_window(
                self._mlx_ptr, self._win_ptr, self._frame_ptr, 0, 0
            )
            # Wait for the GPU read before the next event mutates pixels.
            self._mlx.mlx_sync(
                self._mlx_ptr,
                self._mlx.SYNC_WIN_COMPLETED,
                self._win_ptr,
            )
        except (DisplayError, OSError) as error:
            message = str(error) or type(error).__name__
            print(f"Error: {message}", file=sys.stderr)
            self.render_failed = True
            self._mlx.mlx_loop_exit(self._mlx_ptr)
            return False
        except Exception as error:
            self.callback_error = error
            self._mlx.mlx_loop_exit(self._mlx_ptr)
            return False
        return True

    def key(self, keycode: int, _state: object) -> None:
        """Handle Escape, P, C, and R key events without raising into C."""
        try:
            if keycode == KEY_ESC:
                self._mlx.mlx_loop_exit(self._mlx_ptr)
                return
            pressed = chr(keycode).lower() if 0 <= keycode < 256 else ""
            if pressed == "p":
                self._path_visible = not self._path_visible
            elif pressed == "c":
                self._wall_tile_index = (self._wall_tile_index + 1) % len(
                    _WALL_TILES
                )
                self._background = None
            elif pressed == "r":
                try:
                    self._maze = self._regenerate()
                except OSError as error:
                    message = str(error) or type(error).__name__
                    print(f"Error: {message}", file=sys.stderr)
                    return
                self._background = None
            else:
                return
        except Exception as error:
            self.callback_error = error
            self._mlx.mlx_loop_exit(self._mlx_ptr)
            return
        self.draw()


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
