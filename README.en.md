[한국어](README.md)

# 42 Gyeongsan Portfolio

This repository collects the six core projects I completed in the 42 Gyeongsan Common Core (Circles 0 to 2, May to October 2026), pairing each original submission with a post-submission refactoring comparison.

## Projects

| Project | Circle | Domain | Core topic | Format |
| --- | --- | --- | --- | --- |
| [Libft](libft/README.en.md) | 0 | C | Core C library (`libc`), string, and linked list static library | Solo |
| [get_next_line](get_next_line/README.en.md) | 1 | C | Reading one line at a time from a file descriptor with persistent buffer state | Solo |
| [ft_printf](ft_printf/README.en.md) | 1 | C | Variadic `printf`-family formatted output library | Solo |
| [push_swap](push_swap/README.en.md) | 1 | C | Sorting integers using only two stacks and 11 operations | Team (`jungblee, sumpark`) |
| [Born2beRoot](born2beroot/README.en.md) | 2 | Linux | Minimal Linux server setup (LUKS/LVM, SSH/firewall/SELinux, `sudo`/PAM, `cron` monitoring) | Solo |
| [A-Maze-ing](a-maze-ing/README.en.md) | 2 | Python | Reusable maze generation/pathfinding package and MiniLibX viewer | Team (`jungblee, hyunlee`) |

## Repository layout

```text
42-portfolio/
├── libft/          # submitted/, code-locality/
├── get_next_line/  # submitted/, code-locality/
├── ft_printf/      # submitted/, code-locality/
├── push_swap/      # submitted/, code-locality/
├── born2beroot/    # monitoring.sh, signature.txt
└── a-maze-ing/     # submitted/, code-locality/
```

- `submitted/`: original code submitted for 42 evaluation. Because `born2beroot/` is a system setup project, only its submitted files (`monitoring.sh`, `signature.txt`) live at its root.
- `code-locality/`: post-submission comparisons written with AI coding agents and the [`code-locality`](https://github.com/jungbl33/code-locality) review skill to rethink structure, error handling, and performance while keeping `submitted/` untouched.
  - Each C project includes a `reference/` version without 42 Norm limits and a `norm/` version following 42 Norm.
  - `a-maze-ing/code-locality/` reuses the MiniLibX wheel, type stubs, and PNG assets from `submitted/` instead of duplicating them.

Details, comparisons, and build instructions are in each project's README linked above.
