# 0002: Game modules

Status: Done
Date: 2026-12-22
Related ADRs: 0005 (game modules, one GAME state, games own their pages; Accepted), 0002 (native tests: the new pure class joins the allowlist), 0003 (wire cuts only in game 1:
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

- Until step 6 `main.cpp` reaches the page literals through temporary declarations and keeps its own game 2
  constants; step 6 removes both. Reason: each page header is included by one `.cpp` only, and `main.cpp` serves
  the pages until step 6; found in the review of step 3, agreed by the owner on 2026-12-23.

## Game behaviour and the manual
1. `/admin` and `/code` answer only while game 1 is selected; with game 2 selected they return the 404 text.
   Students in game 2 can no longer reach the wire code page. The manual: update where it mentions these pages
   during game 2.
2. Game 2 counts attempts and switches to double-speed ticking only while the game runs; attempts and the last
   code are cleared at the start. A code sent before the start does not count and does not start ticking. The
   attempt rule itself (the fourth non-empty attempt loses, also when correct), the fixed code and password and
   the case-sensitive compare are unchanged. Two consequences (found in the review of step 5): the serial line
   `webDefusingCode: ...` appears only while the game runs (today at every request, also before the start and
   after the end); and a code sent after the end no longer replaces the win/lose sound by ticking, nor makes the
   buzzer sound again after the 20 s mute.
3. The `Code: XXXX` serial line and the fresh wire order happen only at a game 1 start (today also at a game 2
   start). SSID/password lines and `GAME: n` are unchanged. As a
   consequence a wire that was already cut no longer prints its `Wire cut detected` line again after a game 2 start.
Everything else is identical: display texts, sounds, countdown, 20 s mute, access point and passwords, EEPROM,
the game 1 rules and code, the pages' content.

## Footprint budget
At most +1 KiB flash and +128 B RAM over the baseline of 2026-12-22 (`BASELINE.md`: 29340 B / 562255 B).
Expected: flash +0.3 to +0.8 KiB (vtable, two module objects' methods, dispatcher) minus the removed game
branches in `main.cpp`; RAM about +40 B (two module objects; the web code buffer moves). Step 1 checks where
vtables land on this build (`pio run -v`, `VTABLES_IN_FLASH`). Any step over +2 KiB flash or +256 B RAM asks
first (`memory.md`).

## Open questions
- None blocking.
- If the manual describes `/code` as reachable during game 2, the owner decides whether to keep
  change 1 (plan assumes yes).

## Steps
- [x] 1. Base class and shared web helper — files: new `include/game.hpp` (`Game` with the defaults above,
  `GameStatus`), new
  `include/web_page.hpp` + `src/web_page.cpp` (`sendPageWithTwoFields`, `findPlaceholder`, `fieldLength` moved
  from `main.cpp`, `static` -> namespace functions), `main.cpp` uses the helper — blocked by ADR 0005 — verify:
  build, 0 warnings; footprint; `pio run -v` shows where vtables go; behaviour identical; reviewer.
  - 2026-12-23: done. 0 warnings, 25 host tests pass; RAM 29340 B (+0), flash 562335 B (+80 B over the baseline).
    Vtables land in flash (0x4020....). `game.hpp` is not included by the firmware yet: compiled separately with
    a minimal subclass, without warnings; its cost shows from step 6 on. Moved helper equal to the old text.
- [x] 2. `CodeRules` pure class with tests — files: new `include/games/code_rules.hpp`, `src/games/code_rules.cpp`
  (`start()`, `record(code)` counts a non-empty attempt and remembers whether it equals the fixed code,
  `isWin()` = matched with at most 3 attempts, `isLose()` = more than 3 attempts; constants `MAX_ATTEMPTS`,
  `CODE`), new `test/test_code_rules/test_main.cpp` (empty attempt not counted; wrong x4 loses; correct on 1st
  and 3rd wins; correct on 4th loses; case-sensitive; start resets), `platformio.ini` `+<games/code_rules.cpp>`
  — blocked by ADR 0005 — verify: `pio test -d firmware -e native` green; build.
  - 2026-12-23: done. 0 warnings; 38 host tests pass (13 new); RAM 29340 B (+0), flash 562335 B (+0: the class
    is not used by the firmware yet). `main.cpp` keeps its own copy of the code and the limit until step 6.
- [x] 3. Pages split — files: new `include/games/game_wires_pages.hpp` (`index_html`, `admin_html`, `code_html`),
  new `include/games/game_code_pages.hpp` (`index_html_2`), `website.hpp` removed, `main.cpp` includes both
  (temporarily, still one translation unit) — blocked by ADR 0005 — verify: build; flash byte-identical to
  step 2 (pure text move); `grep -c rawliteral` equals the old count; reviewer checks the header blocks.
  - 2026-12-23: done. 0 warnings, 38 host tests pass; RAM 29340 B (+0), flash 562335 B (+0), `firmware.bin` 566480 B
    (+0). The four literals are identical to those in `website.hpp`, also inside the binary; only their order in
    flash differs.
- [x] 4. `GameWires` module — files: new `include/games/game_wires.hpp`, `src/games/game_wires.cpp`
  (constructor `Wires&`, `Buzzer&`, `const char *ssid`; `start()` = `wires.reset()`; `run()` = take events ->
  `WIRE_CORRECT_HZ` beep / `WIRE_WRONG_HZ` beep + `FAST_TICK_PERIOD_MS`; `isWon()`/`isLost()` from `Wires`;
  default `check()`; `handleWeb()` serves `/`, `/admin`, `/code`), includes `game_wires_pages.hpp`; `main.cpp` replaces that
  include by temporary declarations of the three literals and is otherwise unchanged (module compiled, not yet used) — blocked by ADR 0005 — verify:
  build, 0 warnings; footprint (the unused module code is dropped by the linker, its pages are still used by `main.cpp`; report anyway); reviewer.
  - 2026-12-23: done. 0 warnings, 38 host tests pass; RAM 29340 B (+0), flash 562415 B (+80; +160 B over the
    baseline) although the module code itself is not linked yet. Added `web_page::isUri()` (URI compare in place;
    the core's compare with `F()` makes a temporary `String`), also for step 5. Equivalence with the game 1 code
    in `main.cpp` confirmed by the reviewer.
- [x] 5. `GameCode` module — files: new `include/games/game_code.hpp`, `src/games/game_code.cpp` (constructor
  `Buzzer&`; `CodeRules` inside; `s_webCode`-equivalent buffer of 33 B as a member; `start()` clears rules,
  buffer and pending flag; `handleWeb()` serves `/` and records the `code` argument (`strlcpy`, 32 max) with a
  pending flag; `run()` applies a pending attempt: `record()`, double-speed ticking, serial
  `webDefusingCode: %s`; `isWon()`/`isLost()` from `CodeRules`, default `check()`; `accessPointPassword()`
  returns the fixed game 2 password), includes
  `game_code_pages.hpp`; `main.cpp` replaces that include by a temporary
  declaration of `index_html_2` and keeps its game 2 constants until step 6 — blocked by ADR 0005 — verify: build;
  footprint; reviewer; written trace of 4 attempts with the 4th correct ends in LOST.
  - 2026-12-23: done. 0 warnings, 38 host tests pass; RAM 29340 B (+0), flash 562415 B (+0, module not linked yet;
    +160 B over the baseline). Trace: three wrong codes -> 3 attempts, RUNNING; then `BC84` -> 4 attempts,
    `isLost()` true and `isWon()` false -> LOST. A code sent before `start()` is cleared: not counted.
- [x] 6. `main.cpp` on the game table — files: `main.cpp` (`static GameWires s_gameWires(s_wires, s_buzzer,
  s_ssid)`, `static GameCode s_gameCode(s_buzzer)`, `s_games[]`, `static_assert` <= 9, `MainState` with one
  `GAME`, `stepReady` calls `start()` and applies `accessPointPassword()`, `stepGame` calls `run(now)` then
  `check(s_timer.isTimerZero())` -> WON `startWin()` / LOST `startLose()`, `setupWebServer` = `onNotFound` dispatcher
  -> `handleWeb()` else 404, `handleWireCuts`/`handleWebAttempt`/`stepGame1`/`stepGame2`/`handleRoot`/
  `handleAdmin`/`handleCode`, the temporary page declarations and the game 2 constants removed) — blocked by ADR 0005 — verify: build, 0 warnings; `pio test` green;
  heap/blocking grep 0; footprint within budget; written traces: game 1 full win, game 1 two mistakes, game 2
  4th attempt correct, `/admin` while game 2 selected -> 404, code before start not counted; reviewer.
  Also: comments that name `main.cpp` as the consumer of cut events and wire beeps (`wires.hpp`, `buzzer.hpp`,
  `DESIGN.md` section 2) become the game module.
  - 2026-12-23: done. 0 warnings, 38 host tests pass, heap/blocking grep 0; RAM 29364 B (+24), flash 562327 B (-88):
    +24 B RAM and +72 B flash over the baseline, within the budget. All five traces above, plus time over together
    with a win, the start sequence and requests before the start and after the end, followed in the code by the
    reviewer: as intended, no difference beyond "Game behaviour and the manual". `DESIGN.md` sections 2, 3, 4 and 6
    already updated in this step.
- [x] 7. Documents — files: `DESIGN.md` (sections 2, 3 with the new state set, 4 with per-game pages and the
  dispatcher, 6, 7; new section "How to add a game": files, table entry, pages header, tests, rules to respect),
  `BASELINE.md` (delta line against the 2026-12-22 baseline; `website.hpp` was split in step 3), list for the owner: `firmware/CLAUDE.md` Layout
  (also `web_page.hpp`/`web_page.cpp`, not named in the ADR) and the rule texts named in ADR 0005;
  also not named there but still referring to `website.hpp`: the grep command in `firmware/CLAUDE.md`
  (`--exclude='*_pages.hpp'`), `.claude/rules/memory.md`, the web pages row in `.claude/rules/libraries.md` and
  `.claude/agents/planner.md` (which also looks in `include/*.hpp` only, not in `include/games/`) — verify: reviewer confirms documents match the code.
  - 2026-12-23: done. `DESIGN.md` (section 8 "How to add a game"; its example compiles), `BASELINE.md` (delta) and the
    list "Rule texts for the owner" at the end of this plan. Clean build: 0 warnings, RAM 29364 B, flash 562327 B
    (+0 in this step), 38 host tests pass. The rule texts themselves are still to be changed by the owner.
- [ ] 8. **Still to be done, moved to plan 0003 step 10.** Bench test by the owner — files: none — acceptance: both games play as before; game 1 `/admin` and
  `/code` work; with game 2 selected they give the 404 text; a code sent before the start of game 2 does not
  count and does not start ticking; the 4th attempt loses; a code sent
  after the end changes no sound, also after the 20 s mute; serial lines SSID/password and `GAME: n` unchanged;
  `Code:` only at a game 1 start. Also the bench test of plan 0001 (its step 12), which was not performed for
  lack of a device: run its checks here as well. A difference found here can come from either plan.
  - 2026-12-23, added on the owner's request outside the steps: no access point before the game is chosen (long press);
    from then on the SSID is visible with the password of that game, for game 2 no longer the device password first;
    a client that connects before the start stays connected when the game starts; the new pages of game 1 work on a
    phone.

## Rule texts for the owner (step 7, proposal)
Only the owner changes these files (root `CLAUDE.md`, governance). Following ADR 0005 unless marked (+).
- `firmware/CLAUDE.md`, Layout: (+) `src/main.cpp`: "setup/loop, main state machine, game table, Wi-Fi access point, web
  dispatcher, EEPROM, @version"; new lines `include/game.hpp` "Game: base class of the games, overridable defaults
  (ADR 0005)", `include/games/`, `src/games/` "one module per game, its pure rules and its pages (`*_pages.hpp`)" and
  (+) `include/web_page.hpp` "helpers for the pages (+ src/web_page.cpp)"; `include/website.hpp` removed;
  (+) `wires.hpp`: "cut events for the game module".
- (+) `firmware/CLAUDE.md`, Commands: `--exclude=website.hpp` becomes `--exclude='*_pages.hpp'`.
- `.claude/rules/libraries.md`, table: new row "Game module (rules, sounds and web pages of one game) | a `Game`
  subclass in `firmware/include/games/` + `firmware/src/games/`"; (+) the `main.cpp` row: "Main state machine, game
  table, Wi-Fi access point, web dispatcher, EEPROM"; (+) the web pages row:
  "`firmware/include/games/*_pages.hpp`, `PROGMEM` raw string literals, included by one `.cpp` only".
- `.claude/rules/concurrency.md`: the `main.cpp` row: "the state machine (`MainState`, one `GAME` state), game table,
  Wi-Fi access point, web dispatch, EEPROM"; "A driver reports what happened (for example the `Wires` cut events);
  `main.cpp` or the running game module decides what another driver does with it."
- `.claude/rules/game-and-web.md`: "fixed values in the game 2 module (`src/games/game_code.cpp`,
  `include/games/code_rules.hpp`)";
  "literals in `include/games/*_pages.hpp`"; "`/admin` and `/code` belong to game 1 and answer only while it is
  selected".
- (+) `.claude/rules/memory.md`: "The web pages in `include/games/*_pages.hpp` are the example."
- (+) `.claude/agents/planner.md`: also `include/games/` and `src/games/`; "web pages in `include/games/*_pages.hpp`"
  (twice instead of `website.hpp`), and ask which `Game` modules are involved.
- (+) Small additions: `concurrency.md`, Web handlers: "... and the state machine or the running game decides";
  `libraries.md`, Design rules: "games are listed in `s_games[]`"; `firmware/CLAUDE.md`, Priorities 4: "logic in
  drivers, game modules and pure classes".
