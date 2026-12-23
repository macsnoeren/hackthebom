# 0005: Game modules: one module per game, one GAME state, games own their web pages

Status: Accepted
Date: 2026-12-22
Decided-by: Maurice Snoeren

## Context
After plan 0001 all game logic still sits in `src/main.cpp`: two main states (`GAME_1`, `GAME_2`), two step
functions, the web handlers that branch on the selected game, and the fixed values of game 2. Adding a game
means editing the state machine, the handlers and the selection code in one file. The owner wants the games
kept apart in their own modules, only the selected game's code running, and adding a game to be a matter of
adding a module (planning of plan 0002, 2026-12-22).

Rules involved: `.claude/rules/libraries.md` ("Game state machine, Wi-Fi access point, web routes, EEPROM ->
`main.cpp`"; a game module is a new kind of code without a row), `concurrency.md` (changing the set of main
states needs the owner's agreement; "main.cpp decides what another driver does"), `game-and-web.md` ("the game 2
Wi-Fi password and defuse code are fixed values in `main.cpp`"; "web UI served from `website.hpp`"; new routes
and pages are a plan step), `firmware/CLAUDE.md` Layout, ADR 0002 (native `build_src_filter` allowlist in
`platformio.ini`).

## Options considered
1. Keep everything in `main.cpp`, only tidy the game branches into functions. No rule change, no ADR; adding a
   game still edits the state machine, the handlers and the selection in one file. Footprint equal.
2. Game modules on a small base class `Game` (`include/game.hpp`) with overridable default behaviour: `setup()`
   once at boot to prepare (default: nothing), `start()` at the game start (default: nothing), `run(now)` the
   game's work per iteration while it runs (default: nothing), `check(timeOver)` the decision returning
   RUNNING / WON / LOST (default: LOST when `isLost()` or the time is over, else WON when `isWon()`, else
   RUNNING; a game overrides it for other rules), `isWon()`/`isLost()` (pure virtual, the game's own rules),
   `handleWeb(server)` whether the request was answered (default: no pages), `accessPointPassword()` the
   password while this game runs (default: null = device password). One module per game in
   `src/games/` + `include/games/`, each with its own page literals in its own header (`website.hpp` is split,
   content unchanged). `main.cpp` keeps the drivers, the selection, the time, the countdown, WIN/LOSE/END, the
   access point and EEPROM, and a table `s_games[]`; it has one running state `GAME` and asks the selected module
   each iteration. All web requests go through one dispatcher (`onNotFound`): the selected module answers its
   own URIs, anything else is the 404. Pure rules of a game (today `WireGame`, new `CodeRules` for game 2) stay
   host-tested. Footprint: estimated +0.3 to +0.8 KiB flash (vtable, two modules, dispatcher), about +40 B
   RAM; budget of plan 0002 is +1 KiB flash / +128 B RAM.
3. Make the game modules `IDriver`s in `s_drivers[]`. Rejected: a game holds game decisions and drives the
   buzzer, which `libraries.md` forbids a driver; and a driver's `loop()` runs in every state, while a game must
   run only when selected and started.

## Decision
Proposed: option 2.
- New kind of code, "game module": a `Game` subclass in `include/games/<name>.hpp` + `src/games/<name>.cpp`,
  holding the rules, sounds and web pages of one game; it gets references to the drivers it uses (`Wires`,
  `Buzzer`) and the SSID from `main.cpp` through its constructor; it never touches the display texts of the
  common flow, the countdown, the access point or the state machine. The page literals of a game live in
  `include/games/<name>_pages.hpp`, included by that game's `.cpp` only.
- The main state machine becomes `SELECT_GAME`, `SELECT_TIME`, `READY`, `GAME`, `WIN`, `LOSE`, `END`. In `GAME`,
  `main.cpp` calls `run(now)` of the selected module, then `check(timer.isTimerZero())`: WON -> `WIN` with the
  win tune; LOST -> `LOSE` with the lose sequence. The default `check()` gives LOST priority, as today (a loss or
  time-out in the same iteration overrides a win); a game may override `check()`.
- Web: no per-route registration; one dispatcher asks the selected module `handleWeb(server)`, else 404. Game 1
  owns `/`, `/admin` and `/code`; game 2 owns `/` with the `code` argument.
- Game 2's fixed values (Wi-Fi password, defuse code, 3 attempts) move into its module, values unchanged.
- Selection stays: the button cycles through `s_games[]`, the display shows "9A n" (n = index + 1, at most 9),
  the serial lines `GAME: n` are unchanged.
- Behaviour changes decided by the owner (2026-12-22): (a) `/admin` and `/code` answer only while game 1 is
  selected, otherwise 404; (b) game 2 counts attempts and sets double-speed ticking only while it runs, and
  clears its attempts and last code at start; (c) `Wires::reset()` and the `Code:` serial line happen only at a
  game 1 start; the wires are still sampled in every state (driver), the module reads them only while running.
- `platformio.ini`: `+<games/code_rules.cpp>` in the native `build_src_filter` (as ADR 0002 provides).
- Not decided here: a third game (none is in scope), any display text other than "9A n".

## Consequences
- Player/teacher-visible: (a), (b), (c) above; the teacher manual is updated by the owner where it describes
  `/admin` or `/code` during game 2, early attempts in game 2, or the `Code:` line at a game 2 start.
- Rule texts, by the owner on acceptance: `libraries.md` table gets a row "Game module (rules, sounds and web
  pages of one game) -> a `Game` subclass in `include/games/` + `src/games/`"; `concurrency.md` driver table row for
  `main.cpp` ("the state machine (`MainState`, one `GAME` state), game table, Wi-Fi access point, web dispatch,
  EEPROM") and "A driver reports what happened; `main.cpp` or the running game module decides";
  `game-and-web.md`: "fixed values in the game 2 module", "pages in `include/games/*_pages.hpp`", "`/admin` and
  `/code` belong to game 1 and answer only while it is selected"; `firmware/CLAUDE.md` Layout (new
  `include/game.hpp`, `include/games/`, `src/games/`, `website.hpp` gone).
- `DESIGN.md` sections 2, 3, 4, 6, 7 and a new "How to add a game" section, in the steps that implement this.
- Footprint reported per step against `BASELINE.md` (RAM 29340 B, flash 562255 B).
