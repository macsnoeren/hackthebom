# 0002: Game modules

Status: Draft
Date: 2026-12-22
Related ADRs: 0005 (game modules, one GAME state, games own their pages; Proposed: steps 1-8 are blocked until
it is Accepted), 0002 (native tests: the new pure class joins the allowlist), 0003 (wire cuts only in game 1:
kept, now by construction), 0004 (32-bit time).

## Goal
Keep the games apart: each game is a module behind a small interface, only the selected game's code runs, and
adding a game means adding a module to a table. `main.cpp` keeps the common flow (selection, time, countdown,
win/lose/end, access point, EEPROM) and becomes shorter. The player sees the same two games, except for the
three changes the owner decided (below).

## Scope
- In: `Game` base class with overridable defaults, modules `GameWires` (game 1) and `GameCode` (game 2) with their pages, a pure
  `CodeRules` class with host tests, one `GAME` state, one web dispatcher, `website.hpp` split per game,
  `platformio.ini` native allowlist, `DESIGN.md` and `BASELINE.md`.
- Out: a third game, display texts other than "9A n", the HTML content of the pages, the drivers' behaviour,
  the EEPROM layout, the `IDriver` interface, the version bump, flasher and website.

## Files and drivers involved
| File / driver | What changes |
|---|---|
| firmware/include/game.hpp (new) | `Game` base class: `setup()`, `start()`, `run(now)`, `check(timeOver)` -> `GameStatus` with a default a game may override, pure virtual `isWon()`/`isLost()`, `handleWeb(server)`, `accessPointPassword()` |
| firmware/include/web_page.hpp + src/web_page.cpp (new) | `sendPageWithTwoFields` and its helpers, moved out of `main.cpp`, shared |
| firmware/include/games/game_wires.hpp + src/games/game_wires.cpp (new) | game 1: `Wires` events -> beeps and double speed, win/lose from `Wires`; pages `/`, `/admin`, `/code` |
| firmware/include/games/game_wires_pages.hpp (new) | `index_html`, `admin_html`, `code_html` moved from `website.hpp`, text unchanged |
| firmware/include/games/code_rules.hpp + src/games/code_rules.cpp (new, pure) | attempts, compare with the fixed code, win/lose rule of game 2; host-tested |
| firmware/include/games/game_code.hpp + src/games/game_code.cpp (new) | game 2: records the `code` argument, counts while running, double speed; fixed Wi-Fi password and code; page `/` |
| firmware/include/games/game_code_pages.hpp (new) | `index_html_2` moved from `website.hpp`, text unchanged |
| firmware/include/website.hpp | removed (split into the two page headers) |
| firmware/src/main.cpp | `s_games[]` table, `GAME` state, web dispatcher, time-out and win/lose sounds in the common flow; game code and game 2 values gone |
| firmware/test/test_code_rules/ (new) | Unity suite for `CodeRules` |
| firmware/platformio.ini | `+<games/code_rules.cpp>` in the native `build_src_filter` (ADR 0005) |
| firmware/docs/DESIGN.md, BASELINE.md | sections 2, 3, 4, 6, 7, new "How to add a game"; footprint delta |

## Decisions
- Behaviour identical to today except the three owner-decided changes under "Game behaviour and the manual".
  Reason: owner, "opschonen waar de scheiding dat vraagt".
- A game module owns its web pages and URIs; `/admin` and `/code` belong to game 1. Reason: owner.
- Selection as today: button cycles through the table, display "9A n", serial `GAME: n` byte-identical.
  Reason: owner; the single digit limits the table to 9 games (`static_assert`).
- Pure logic apart and host-tested (`WireGame`, new `CodeRules`); the modules talk to the drivers and are
  tested on the bench. Reason: owner; little extra code.
- One `GAME` state; `main.cpp` calls `run(now)` and then `check(timeOver)`; the default `check()` in the base
  class gives LOST priority (a loss or time-out in the same iteration overrides a win, as today) and a game may
  override it; the win/lose sounds stay in `main.cpp`. Reason: owner ("setup, run, check with overridable
  default"); ADR 0005.
- Modules get driver references through their constructors; drivers keep knowing no other driver. The access
  point stays in `main.cpp`: a module only names the password to use (`accessPointPassword()`, null = device
  password). Reason: `libraries.md` keeps Wi-Fi in `main.cpp`.
- Web dispatch through `onNotFound`: the selected module matches `server.uri()` itself; unanswered -> the
  existing 404. Reason: the core offers no way to unregister routes per selection; one dispatcher is smaller.
- `website.hpp` is split by moving text only; the literals keep their names; each page header is included by
  exactly one `.cpp` (the literals are definitions). Reason: one translation unit per definition.
- Footprint budget: at most +1 KiB flash and +128 B RAM over `BASELINE.md` (29340 B RAM, 562255 B flash).
  Reason: owner.

## Game behaviour and the manual
1. `/admin` and `/code` answer only while game 1 is selected; with game 2 selected they return the 404 text.
   Students in game 2 can no longer reach the wire code page. The manual: update where it mentions these pages
   during game 2.
2. Game 2 counts attempts and switches to double-speed ticking only while the game runs; attempts and the last
   code are cleared at the start. A code sent before the start does not count and does not start ticking. The
   attempt rule itself (the fourth non-empty attempt loses, also when correct), the fixed code and password and
   the case-sensitive compare are unchanged.
3. The `Code: XXXX` serial line and the fresh wire order happen only at a game 1 start (today also at a game 2
   start). SSID/password lines and `GAME: n` are unchanged.
Everything else is identical: display texts, sounds, countdown, 20 s mute, access point and passwords, EEPROM,
the game 1 rules and code, the pages' content.

## Footprint budget
At most +1 KiB flash and +128 B RAM over the baseline of 2026-12-22 (`BASELINE.md`: 29340 B / 562255 B).
Expected: flash +0.3 to +0.8 KiB (vtable, two module objects' methods, dispatcher) minus the removed game
branches in `main.cpp`; RAM about +40 B (two module objects; the web code buffer moves). Step 1 checks where
vtables land on this build (`pio run -v`, `VTABLES_IN_FLASH`). Any step over +2 KiB flash or +256 B RAM asks
first (`memory.md`).

## Open questions
- None blocking. If the manual describes `/code` as reachable during game 2, the owner decides whether to keep
  change 1 (plan assumes yes).

## Steps
- [ ] 1. Base class and shared web helper — files: new `include/game.hpp` (`Game` with the defaults above,
  `GameStatus`), new
  `include/web_page.hpp` + `src/web_page.cpp` (`sendPageWithTwoFields`, `findPlaceholder`, `fieldLength` moved
  from `main.cpp`, `static` -> namespace functions), `main.cpp` uses the helper — blocked by ADR 0005 — verify:
  build, 0 warnings; footprint; `pio run -v` shows where vtables go; behaviour identical; reviewer.
- [ ] 2. `CodeRules` pure class with tests — files: new `include/games/code_rules.hpp`, `src/games/code_rules.cpp`
  (`start()`, `record(code)` counts a non-empty attempt and remembers whether it equals the fixed code,
  `isWin()` = matched with at most 3 attempts, `isLose()` = more than 3 attempts; constants `MAX_ATTEMPTS`,
  `CODE`), new `test/test_code_rules/test_main.cpp` (empty attempt not counted; wrong x4 loses; correct on 1st
  and 3rd wins; correct on 4th loses; case-sensitive; start resets), `platformio.ini` `+<games/code_rules.cpp>`
  — blocked by ADR 0005 — verify: `pio test -d firmware -e native` green; build.
- [ ] 3. Pages split — files: new `include/games/game_wires_pages.hpp` (`index_html`, `admin_html`, `code_html`),
  new `include/games/game_code_pages.hpp` (`index_html_2`), `website.hpp` removed, `main.cpp` includes both
  (temporarily, still one translation unit) — blocked by ADR 0005 — verify: build; flash byte-identical to
  step 2 (pure text move); `grep -c rawliteral` equals the old count; reviewer checks the header blocks.
- [ ] 4. `GameWires` module — files: new `include/games/game_wires.hpp`, `src/games/game_wires.cpp`
  (constructor `Wires&`, `Buzzer&`, `const char *ssid`; `start()` = `wires.reset()`; `run()` = take events ->
  `WIRE_CORRECT_HZ` beep / `WIRE_WRONG_HZ` beep + `FAST_TICK_PERIOD_MS`; `isWon()`/`isLost()` from `Wires`;
  default `check()`; `handleWeb()` serves `/`, `/admin`, `/code`), includes `game_wires_pages.hpp`; `main.cpp` no longer includes
  that page header but is otherwise unchanged (module compiled, not yet used) — blocked by ADR 0005 — verify:
  build, 0 warnings; footprint (unused module is dropped by the linker; report anyway); reviewer.
- [ ] 5. `GameCode` module — files: new `include/games/game_code.hpp`, `src/games/game_code.cpp` (constructor
  `Buzzer&`; `CodeRules` inside; `s_webCode`-equivalent buffer of 33 B as a member; `start()` clears rules,
  buffer and pending flag; `handleWeb()` serves `/` and records the `code` argument (`strlcpy`, 32 max) with a
  pending flag; `run()` applies a pending attempt: `record()`, double-speed ticking, serial
  `webDefusingCode: %s`; `isWon()`/`isLost()` from `CodeRules`, default `check()`; `accessPointPassword()`
  returns the fixed game 2 password), includes
  `game_code_pages.hpp`; game 2 constants removed from `main.cpp` — blocked by ADR 0005 — verify: build;
  footprint; reviewer; written trace of 4 attempts with the 4th correct ends in LOST.
- [ ] 6. `main.cpp` on the game table — files: `main.cpp` (`static GameWires s_gameWires(s_wires, s_buzzer,
  s_ssid)`, `static GameCode s_gameCode(s_buzzer)`, `s_games[]`, `static_assert` <= 9, `MainState` with one
  `GAME`, `stepReady` calls `start()` and applies `accessPointPassword()`, `stepGame` calls `run(now)` then
  `check(s_timer.isTimerZero())` -> WON `startWin()` / LOST `startLose()`, `setupWebServer` = `onNotFound` dispatcher
  -> `handleWeb()` else 404, `handleWireCuts`/`handleWebAttempt`/`stepGame1`/`stepGame2`/`handleRoot`/
  `handleAdmin`/`handleCode` removed) — blocked by ADR 0005 — verify: build, 0 warnings; `pio test` green;
  heap/blocking grep 0; footprint within budget; written traces: game 1 full win, game 1 two mistakes, game 2
  4th attempt correct, `/admin` while game 2 selected -> 404, code before start not counted; reviewer.
- [ ] 7. Documents — files: `DESIGN.md` (sections 2, 3 with the new state set, 4 with per-game pages and the
  dispatcher, 6, 7; new section "How to add a game": files, table entry, pages header, tests, rules to respect),
  `BASELINE.md` (delta line against the 2026-12-22 baseline), list for the owner: `firmware/CLAUDE.md` Layout
  and the rule texts named in ADR 0005 — verify: reviewer confirms documents match the code.
- [ ] 8. Bench test by the owner — files: none — acceptance: both games play as before; game 1 `/admin` and
  `/code` work; with game 2 selected they give the 404 text; a code sent before the start of game 2 does not
  count and does not start ticking; the 4th attempt loses; serial lines SSID/password and `GAME: n` unchanged;
  `Code:` only at a game 1 start. Also the bench test of plan 0001 (its step 12), which was not performed for
  lack of a device: run its checks here as well. A difference found here can come from either plan.
