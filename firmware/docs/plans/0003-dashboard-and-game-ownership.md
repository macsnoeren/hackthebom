# 0003: Dashboard at boot, and games that own what they use

Status: Done
Date: 2026-12-23
Related ADRs: 0006 (a game is created when chosen and owns what only it uses; Accepted), 0007 (open access point with a
dashboard; Accepted), 0005 (game modules), 0002 (native test allowlist)

## Goal
When the bomb is switched on, the teacher can connect without a password and read a dashboard: what this kind of escape
room is, how to start a game, and a tile per game with an introduction. `main.cpp` keeps only what all games share: a
game is created when it is chosen and brings its own driver, password and pages. This settles the 16 open `FB:` comments in `main.cpp`.

## Scope
- In: storage module for the EEPROM, game 1 owning `Wires` and its password, creating the chosen game in one fixed
  buffer, open network with dashboard and information pages, "not found" page in the same style, tidier state machine,
  serial warning for a slow loop, documents.
- Out: a third game, choosing a game from the web page, an ERROR state, a change of the EEPROM layout, the rules and pages
  of both games, the flasher, the website, the version number (owner).

## Files and drivers involved
| File / driver | What changes |
|---|---|
| firmware/include/storage.hpp + src/storage.cpp (new) | EEPROM access and the documentation of the layout |
| firmware/include/game.hpp | `GameContext`, `GameInfo`, `accessPointName()`; `setup()` runs at the choice |
| firmware/include/games/game_wires.hpp + src/games/game_wires.cpp | owns `Wires` and the password |
| firmware/include/games/game_code.hpp + src/games/game_code.cpp | gets the `GameContext`; its `GameInfo` |
| firmware/include/games/*_pages.hpp | the information text of each game, next to its pages |
| firmware/include/dashboard.hpp + src/dashboard.cpp, include/dashboard_pages.hpp (new) | dashboard, information page, "not found" page, shared style |
| firmware/include/loop_monitor.hpp + src/loop_monitor.cpp (new, pure) | longest iteration, and when to warn |
| firmware/test/test_loop_monitor/ (new) | Unity suite |
| firmware/platformio.ini | `+<loop_monitor.cpp>` in the native `build_src_filter` (approved with this plan) |
| firmware/src/main.cpp | table of games, buffer, two phases of the access point, one place for state transitions |
| firmware/docs/DESIGN.md, BASELINE.md | facts and footprint |
| Driver `Wires` | code unchanged; its instance moves from `main.cpp` to `GameWires` |

## Decisions
Decided by the owner on 2026-12-23:
- The dashboard has general information and a tile per game; a tile opens an introduction, what the game is and who it is
  for, never the answer.
- A game is created only when it is chosen, as a recorded exception to the memory rules.
- No ERROR state: a slow loop gives a warning on the serial port only.
- The dashboard has a short manual of the bomb, at least how to start a game.
- Open network name `HTB-<chip id>-INFO`; one client, before the choice as well as during a game.

Proposed in this plan and agreed by the owner on 2026-12-23:
- The dashboard is in English. Reason: all pages on the device are.
- The dashboard only informs; the button chooses. Reason: anyone can join the open network.
- One fixed buffer of the size of the largest game, no heap. Reason: ADR 0006.
- Tiles are generated from the table of games. Reason: a new game appears without editing the dashboard.
- Client requests are compared with the fixed address of each game; no number or name from the request selects a game.
  Reason: `game-and-web.md`, client input never selects a pointer.
- Warning when one `loop()` iteration takes more than 50 ms, at most once per 10 s, with the longest time and the part of
  it spent on the web server. Reason: tells a slow game from a slow page. The guideline stays 10 ms; the bench test shows
  whether 50 ms is the right limit.

## Game behaviour and the manual
1. Before the choice there is an open network `HTB-<chip id>-INFO` with the dashboard. At the choice it disappears and the
   network of the game appears; the teacher or player has to connect again. The dashboard has a short manual of the bomb.
2. A new or erased bomb creates its game 1 password the first time game 1 is chosen, not at the first boot. For a sticker:
   choose game 1 once and read the serial port. **Passwords already stored, and so the stickers, stay the same.**
3. The serial port shows name and password at the choice and at the start, no longer at boot; for game 2 now the password
   of game 2. `Code:` no longer appears before game 1 is chosen; `Wire cut detected` only while game 1 runs, so also
   not after the end.
4. The "not found" page is a styled page without the list of URI, method and arguments.
Unchanged: rules, codes, passwords, network name during a game, pages of the games, display, sounds, countdown.

## Footprint budget
Reference (2026-12-23, before this plan): RAM 29360 B, flash 329423 B of 958448 B (34 %).
- Whole plan: at most +12 KiB flash, almost all of it page text and style, and +128 B RAM. The owner approved this
  (`memory.md`, above +2 KiB flash); step 5 is the only step expected to pass that limit.
- RAM: about -30 B for the games, a few dozen bytes for the loop monitor and the second network name.
- Heap: the 512 B copy of the EEPROM is returned after use. The owner reads the free heap on the bench (step 10).

## Open questions
None. The texts of the dashboard (step 5) were supplied and approved by the owner on 2026-12-23.

## Steps
Every step: build without warnings, host tests, `clang-format` on changed lines, blocking/heap grep, footprint,
`rules-reviewer`; the `FB:` comments it settles are removed.

- [x] 1. Storage module — files: new `storage.hpp`/`.cpp` (layout documented in the header; load and save the game 1
  digits, with the marker; close the EEPROM after use), `main.cpp` uses it — blocked by ADR 0006 — verify: written trace
  for marker present, marker absent and failed commit; addresses and values identical to today.
  - 2026-12-23: done. 0 warnings, 38 host tests pass; RAM 29360 B (+0), flash 329663 B (+240). Traces confirmed by the
    reviewer. Compared on the PC with the old code on a simulated EEPROM (not kept as a test): reads the same password
    from 1000 random contents without writing, and writes the same bytes. A failed write keeps the serial line.
- [x] 2. Game 1 owns its things — files: `game.hpp` (`GameContext`, `accessPointName()`), `game_wires.*` (`Wires` and
  password as members, `Wires::loop()` in `run()`), `game_code.*`, `main.cpp` (`s_wires`, `s_password` and `setupPassword()`
  gone; prints what the game returns) — blocked by ADR 0006 — verify: written traces: full win, two mistakes, wire cut
  before the start; reviewer compares with the old order of calls.
  - 2026-12-23: done. 0 warnings, 38 host tests pass; RAM 29364 B (+4), flash 329843 B (+180). Traces by the reviewer: same
    order of calls, rules, sounds, pages, names and passwords. One serial difference that ADR 0006 does not name: no
    `Wire cut detected` line after the end of the game; reported to the owner. The games are still set up at boot, so
    `Code:` still appears there until step 3.
- [x] 3. Create the game at the choice — files: `main.cpp` (table with a construct function per game, one aligned `static`
  buffer sized at compile time, `setup()` after construction) — blocked by ADR 0006 — verify: buffer size in the map file
  equals the largest game; no heap call added; no use of a game before the choice; footprint.
  - 2026-12-23: done. 0 warnings, 38 host tests pass; RAM 29324 B (-40), flash 329843 B (+0). `s_gameBuffer` is 68 B in
    `firmware.elf`, the size of `GameWires` (`GameCode` is 44 B). Reviewer: no use of a game before the choice, created
    once, every member set by a constructor, no behaviour difference beyond "Game behaviour and the manual".
- [x] 4. "Not found" page — files: new `dashboard.hpp`/`.cpp` and `dashboard_pages.hpp` (shared style, "not found" page),
  `main.cpp` (`handleNotFound()` and its texts gone) — blocked by ADR 0007 — verify: status 404, nothing of the request in
  the answer; screenshot at phone and laptop width.
  - 2026-12-23: done. 0 warnings, 38 host tests pass; RAM 29308 B (-16), flash 331559 B (+1716). Rendered in Firefox at 500 and
    1100 px. Reviewer: `Cache-Control: no-store` (ADR 0007) and visible sparks added, a sentence that invited searching
    removed. The page text still has to be approved by the owner, with the texts of step 5. Found outside this step: the
    sparks on the page of game 2 are drawn in the colour of the wire and so are invisible (`game_code_pages.hpp`);
    repaired on 2026-12-23 at the request of the owner.
- [x] 5. Dashboard (general information, short manual, tiles) and information pages. The manual, from `DESIGN.md` section 3:
  short press = next game, long press (2 s) = confirm; short press = 5 minutes more, long press = confirm; short press =
  start; and that this network disappears once a game is chosen — files: `dashboard.*`, `dashboard_pages.hpp`, `game.hpp` (`GameInfo`), the
  information text in both `*_pages.hpp` — blocked by ADR 0007 and by the owner's approval of the texts, shown in the chat
  first — verify: screenshots; no external sources; no password, code, wire order, `/admin` or `/code` in any text (grep);
  exact Content-Length; flash within budget. Not reachable yet.
  - 2026-12-23: done. 0 warnings, 38 host tests pass; RAM 29308 B (+0), flash 332247 B (+688) as long as nothing calls the
    dashboard; measured with a temporary call in a copy: RAM 29352 B (+44), flash 336819 B (+5260). `dashboard.cpp` run on
    the PC with a simulated web server (not kept as a test): Content-Length equal to the bytes sent for all pages, unknown
    addresses give the 404. Rendered in Firefox at 500 and 1100 px. Texts approved by the owner, also that of the "not
    found" page. Reviewer: no errors; two document texts completed.
- [x] 6. Two phases of the access point — files: `main.cpp` (open network and server in `setup()`, switch at the choice,
  dispatcher: dashboard before, game after) — blocked by ADR 0007 — verify: written traces of the requests `/`,
  `/games/wires`, `/admin` before the choice and with each game; server is started once; no 1 s wait in `loop()`. The create function and the `INFO` of a
  game go in one row of one table, so that the number on a tile is always the number on the display.
  - 2026-12-23: done. 0 warnings, 38 host tests pass; RAM 29368 B (+60), flash 336935 B (+4688, almost all of it the dashboard
    of step 5, which is now called). `main.cpp` run on the PC with simulated drivers and Wi-Fi (not kept as a test): requests
    before the choice, after it and during the game, for both games, as in ADR 0007; web server started once, access point set
    twice. Reviewer: no errors; one outdated text and two comments corrected. For step 8: a request that is waiting at the
    moment of the choice can hold the loop for some seconds (the core waits for a client that is gone), before the countdown.
- [x] 7. Tidier state machine — files: `main.cpp` (every step function returns the next state; what happens on entering a
  state stands in one function; the commented-out test block in `setup()` removed) — same states and transitions —
  verify: transition table of `DESIGN.md` section 3 checked line by line by the reviewer.
  - 2026-12-23: done. 0 warnings, 38 host tests pass; RAM 29368 B (+0), flash 337095 B (+128; the sparks of
    game 2 took +32 before this step). Reviewer: no errors, texts made precise. Old and new `main.cpp` run side
    by side on the PC with simulated drivers (not kept as a test): 1500 random games give the same calls in the same order;
    only `YEAH` and `LOSE` appear one loop iteration earlier.
- [x] 8. Warning for a slow loop — files: new `loop_monitor.*` (pure), `test_loop_monitor/`, `platformio.ini`, `main.cpp`;
  `game.hpp` states the requirement that a game does not block — verify: host tests: below, at and above the limit, at
  most one warning per 10 s, `millis()` wrap.
  - 2026-12-23: done. 0 warnings, 48 host tests pass (10 new); RAM 29392 B (+24), flash 337331 B (+236). A slow iteration
    within 10 s after a warning is not lost: the longest one gives the next warning. All `FB:` comments are settled. Reviewer: code
    correct; the test of the wrap was too weak and was made stricter.
- [x] 9. Documents — files: `DESIGN.md` (sections 2 to 6 and "How to add a game"), `BASELINE.md`, a list of the rule texts
  for the owner (also `memory.md`, EEPROM: the layout is documented in `storage.hpp`) — verify: reviewer checks the documents against the code; no `FB:` left in `main.cpp`.
  - 2026-12-23: done. Clean build: RAM 29392 B, flash 337331 B, together +32 B and +7908 B for the plan, within the budget. The
    texts for the owner are in `0003-rule-texts.md` (completed after the review). `flasher/README.md` corrected at the
    request of the owner: the password of game 1 is made and printed when game 1 is chosen, no longer at every start.
- [ ] 10. Bench test by the owner — files: none — acceptance: dashboard on a phone without a password; network changes at
  the choice and the phone connects with the sticker of game 1, also when
  the teacher was still connected to the open network with another device (one client at a time); **the password is still
  the one on the sticker after the update**; both games play as before; "not found" page; no loop warnings during a whole game, or a new limit; free heap
  noted. **Still to be done here, not performed yet for lack of a device: the bench
  tests of plan 0002 step 8 and plan 0001 step 12, with all checks listed there.**
  - 2026-12-23: plan set to Done by the owner without this step; the owner tests the bomb later. A problem found then is a new
    plan or fix.

| `FB:` comments in `main.cpp` | Step |
|---|---|
| EEPROM in a library with its own documentation | 1 |
| password belongs to game 1 (3x), SSID and password belong to the game, `Wires` belongs to game 1, empty password = open, print the access point for the game | 2 |
| create a game only when chosen, initialise after the choice | 3 |
| "not found" page, default page in a library | 4 |
| landing page | 5 and 6 |
| no password at the start | 6 |
| tidier state machine | 7 |
| a game may not block, time the loop | 8 |
