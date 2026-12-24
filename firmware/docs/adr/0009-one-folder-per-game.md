# 0009: One folder per game

Status: Accepted
Date: 2026-12-24
Decided-by: Maurice Snoeren

## Context
ADR 0005 puts the game modules in `include/games/` + `src/games/`. With three games there are 13 files in two flat
directories, and names such as `wire_game` and `code_rules` do not tell which game they belong to. The owner finds the
games hard to tell apart and wants a subdirectory per game with its own README (2026-12-24).

Rules involved: the layout in `firmware/CLAUDE.md`, the tables in `.claude/rules/libraries.md`, the paths in
`memory.md`, `game-and-web.md` and `.claude/agents/planner.md`, and `platformio.ini` (native `build_src_filter`, ADR
0002).

## Options considered
1. A folder per game in both trees (`include/games/game1_wires/` and `src/games/game1_wires/`). Keeps the split
   between headers and sources, but a game is still in two places and its README in one of them.
2. One folder per game under `src/games/`, headers included. Everything of a game is in one place. PlatformIO has
   `src/` on the include path, so `#include <games/game1_wires/game_wires.hpp>` works in the firmware and in the host
   tests. The headers of the games are no longer in `include/`.

Neither option changes the footprint, the game or the teacher manual.

## Decision
Proposed: option 2.
- `src/games/game<n>_<name>/` holds the module, the pure rules, the pages and a `README.md` of one game:
  `game1_wires`, `game2_code`, `game3_hash`. `<n>` is the number on the display, so the position in `s_games[]`.
- `include/games/` is gone. This replaces the file locations in ADR 0005; everything else in ADR 0005 stays.
- File and class names do not change. A game that builds on another one (game 3 on game 1, ADR 0008) includes its
  header from the folder of that game.
- The `Wires` driver stays with the other drivers in `include/` and `src/`: it is hardware.
- `src/games/README.md` gives the overview. The READMEs are public on GitHub: they hold no solution, code or password
  and refer to the teacher manual.

## Consequences
- Footprint: none (RAM 29428 B, flash 341507 B before and after). Loop timing, drivers, game behaviour, teacher manual
  and release: no change.
- `platformio.ini`: the two paths of `wire_game.cpp` and `code_rules.cpp` in the native `build_src_filter`.
- Moving a game to another place in `s_games[]` means renaming its folder.
- Rule texts: `firmware/CLAUDE.md` (layout), `libraries.md`, `memory.md`, `game-and-web.md`,
  `.claude/agents/planner.md`.
- `docs/DESIGN.md` sections 2, 3, 4 and 8 have the new paths. Older plans, ADRs and `docs/BASELINE.md` keep the paths
  of their time.
