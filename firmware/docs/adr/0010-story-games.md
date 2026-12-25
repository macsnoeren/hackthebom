# 0010: Five games with a story, and what a game may ask of main.cpp

Status: Proposed
Date: 2026-12-24
Decided-by:

## Context
The owner chose five of the worked-out story lines to be built and tried on the bomb (2026-12-24): the sloppy technician,
Erik's memory, the bomb that talks too much, the factory under pressure and the forged update. Each ends with the wire code
of game 1. They need things that the rules do not allow without a decision:
- new pages and two new TCP ports (`game-and-web.md`);
- a word on the display during the countdown, a ticking that carries bits, and time taken off the countdown, while a game does
  not touch the display or the countdown (`concurrency.md`);
- more than +2 KiB flash and +256 B RAM (`memory.md`);
- six new pure classes in the native `build_src_filter` of `platformio.ini`.

The owner agreed to build this on the branch `dev-new-games-trial` with this ADR as a proposal, to extend `Timer` and `Buzzer`,
and to print the secrets on the serial port. The penalty of game 7 was part of the story line that the owner chose; `Timer`
got a second addition for it.

## Options considered
1. A common base `GameStory`, derived from `GameWires`, and a game that asks `main.cpp` for the display and the countdown
   through two methods with a default. The old games do not change.
2. Give a game access to `Timer` through `GameContext`. Less code, but every game can then change the display and the time.
3. Five games on their own, each with a copy of the wires. No link with game 1, but five copies of its logic.

## Decision
Proposed: option 1.
- Games 4 to 8 in folders of their own (ADR 0009); `src/games/game_story.hpp`, `.cpp` is shared by them. Their pages open at the start
  of the clock, because the secrets are drawn there. `/admin` and `/code` do not exist in these games.
- `Game::takeFlashText()` and `Game::takePenaltyMinutes()`: a request that `main.cpp` takes after every `run()` and passes to `Timer`.
- `Timer::flashText()` (30 ms) and `Timer::subtractMinutes()`; `Buzzer::startRhythm()`. No new driver, no new main state.
- `GameWires::startMistakeTicking()` can be overridden, so that the rhythm of game 6 survives a mistake.
- Game 4 listens on TCP 2323 and game 7 on TCP 502, only while the game is chosen and from its start. The Modbus server is our own
  code; no new library.
- The core keeps the `Cookie` header of a request, for game 4.
- The serial port prints the secrets of these games, as in games 1 and 3. The USB cable is the power supply; during a game it
  must be in a charger, not in a laptop of the players.

Intentional weaknesses, not to be "fixed": the default login, the report that is only left out of a list and the role in a
cookie (4); the backup with the hash, the password from facts and the predictable numbers (5); the name on the display, the
time of the PIN check and the ticking (6); Modbus without a login and the old register table on the website (7); the
key stream that is used twice and the checksum instead of a signature (8).

Not in this decision: story line 6 (a second ESP as remote control) and 7 (a USB stick, ESP32-S3). They need hardware that
is not there yet. `Timer::showGameSelection()` has one digit, so there is room for one more game.

## Consequences
- Footprint: +24424 B flash, +1164 B RAM.
- `s_gameBuffer` grows to the largest game. A connection to a new port costs heap in the core while it is open.
- A change to `GameWires` now changes games 3 to 8 too.
- The website gets the page `service.html` in four languages and the folder `downloads/`. The website and the firmware have to
  agree; the README of each game says on what.
- The teacher manual gets five new chapters, by the owner.
- Rule texts to change on acceptance, by the owner: `game-and-web.md` (the weaknesses above, the ports, the password of the bomb
  for games 1 and 3 to 8, `/admin` and `/code` only in games 1 and 3, wire cuts in games 1 and 3 to 8); `concurrency.md` (the two
  requests of a game, `Wires` inherited by games 3 to 8); `libraries.md` (`GameStory`); `firmware/CLAUDE.md` (the layout).
