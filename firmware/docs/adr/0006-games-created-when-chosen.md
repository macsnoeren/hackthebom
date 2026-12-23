# 0006: A game is created when it is chosen and owns everything only it uses

Status: Accepted
Date: 2026-12-23
Decided-by: Maurice Snoeren

## Context
ADR 0005 made every game a module, but `main.cpp` still creates all games at boot as `static` objects, and it still
holds things that belong to one game only: the `Wires` driver, the 20-digit password and its EEPROM code are used by
game 1 alone. The owner wants (planning of plan 0003, 2026-12-23) that a game takes memory only once it is chosen, so
that the number of games is not something to watch, and that `main.cpp` holds nothing of a single game.

Measured on 2026-12-23: `GameWires` 16 B, `Wires` 36 B, `GameCode` 44 B of RAM; the pages are in flash. Ten games of
this size would take about 0.5 KiB, so the gain today is small. The owner chooses it to be free of this limit when
later games need larger buffers.

Rules involved: `memory.md` ("static allocation by default", "no `new` in `loop()`"), `libraries.md` ("instances are
globals in `main.cpp`, created once, listed in `s_drivers[]`"; "EEPROM -> `main.cpp`"), `concurrency.md` (driver table;
"adding, splitting or removing a driver" needs agreement), ADR 0005 (game instances and `setup()` at boot).

## Options considered
1. Keep all games `static`. No exception needed; every game costs its RAM all the time.
2. `new` on the heap at the choice. Only the chosen game takes memory, but the allocation can fail at run time and it
   breaks "no `new` in `loop()`".
3. One `static` buffer as large as the largest game; the chosen game is constructed in it with placement `new`. No heap,
   cannot fail, the size is known at build time and shows in the `RAM:` line. RAM is that of the largest game, not of the
   sum. The word `new` appears in the code and needs the marker.

## Decision
Option 3.
- `main.cpp` has one table entry per game: its information for the dashboard (ADR 0007) and a function that constructs
  it. The size and alignment of the buffer follow from the game types at compile time; a game that does not fit does not
  build. The line with placement `new` is marked `// DYN-ALLOC-OK: placement new in a static buffer, no heap (ADR 0006)`.
- A game is constructed exactly once per power cycle, at the long press in `SELECT_GAME`, and never destroyed. Then
  `setup()` is called once. `Game::setup()` therefore moves from boot to the choice.
- This exception is for games only. Drivers, buffers and everything else stay `static`.
- A game gets one `GameContext` with references to what all games share: the `Buzzer` and the default access point name.
  A driver that only one game uses is a member of that game: `Wires` moves into `GameWires`, which calls its `setup()`
  and, while the game runs, its `loop(now)`. `s_drivers[]` keeps `Timer`, `Buzzer` and `Button`.
- Name and password of the access point come from the game: `accessPointName()` (default: `HTB-<chip id>`) and
  `accessPointPassword()` (default: empty, an open network). Both present games keep the name and password they have.
- EEPROM gets its own module, `include/storage.hpp` + `src/storage.cpp`. Its header is the one place that documents the
  layout; `DESIGN.md` refers to it. **The layout does not change** (marker `0x55` at byte 0, 20 digits at bytes 1..20),
  so existing stickers stay valid. The module opens the EEPROM, reads or writes, and closes it again, which returns the
  512 B copy to the heap. `GameWires` loads or creates its password through it in `setup()`.

Not done: no heap allocation of games, no second game in the same power cycle, no change of the EEPROM layout, no change
of the `IDriver` interface.

## Consequences
- Player/teacher-visible, for the manual:
  - A new or erased bomb creates its password when game 1 is chosen for the first time, not at the first boot. To read
    the password for the sticker: choose game 1 once.
  - The serial port shows the password at the choice and at the start of the game, no longer at boot. For game 2 it shows
    the game 2 password; until now it showed the device password there.
  - `Code: XXXX` and `Setup Wires Ready!` no longer appear at boot, but when game 1 is chosen. The valid code is still
    the one printed at the start. `Wire cut detected` no longer appears before the start of game 1.
  - A wire that is already cut at the start counts as before.
- RAM: about 30 B less now, and no growth with the number of games beyond the largest one and its table entry.
- Rule texts, by the owner on acceptance: `memory.md` (third allowed case: placement `new` of the chosen game);
  `libraries.md` (a driver that one game uses is a member of that game; EEPROM -> `storage`); `concurrency.md` (`Wires`
  belongs to game 1; EEPROM leaves the `main.cpp` row); `game-and-web.md` ("printed at boot" becomes "when the game is
  chosen"); `firmware/CLAUDE.md` Layout.
- Supersedes ADR 0005 where it says that instances are created at boot, that `setup()` runs at boot and that the module
  gets `Wires` and the SSID from `main.cpp`. The rest of ADR 0005 stays.
