# Rule texts for the owner (plan 0003 step 9)

Proposals for `firmware/CLAUDE.md` and `.claude/`, which only the owner changes. They bring the texts in line with ADRs
0005, 0006 and 0007 (Accepted) and the code after plan 0003. Nothing here is a new rule, except where it says **new**.
This list replaces the one at the end of plan 0002, which was not applied yet.

**Applied on 2026-12-23**, on the instruction of the owner.

## `firmware/CLAUDE.md`
**Layout**: replace the lines from `src/main.cpp` up to and including `include/website.hpp` by:
```
  src/main.cpp              # setup/loop, main state machine, table of games, access point, web dispatcher, @version
  include/board.h           # pins, display address, bus speeds, serial baud: the one source of hardware facts
  include/driver.h          # IDriver interface: setup, loop(now), reset, sleep, wakeup
  include/timer.hpp         # Timer driver: display and countdown on Countdown, fixed 1000 ms grid; header-only
  include/buzzer.hpp        # Buzzer driver (+ src/buzzer.cpp): ticking, tunes, requested beeps; non-blocking
  include/button.hpp        # Button driver (+ src/button.cpp): 10 ms sampling debounce, short and long press
  include/wires.hpp         # Wires driver (+ src/wires.cpp): debounce, feeds WireGame, cut events; owned by game 1
  include/countdown.hpp     # Countdown (+ src/countdown.cpp): pure MM:SS arithmetic, host-tested
  include/loop_monitor.hpp  # LoopMonitor (+ src/loop_monitor.cpp): pure, when to warn about a slow loop, host-tested
  include/storage.hpp       # storage (+ src/storage.cpp): the only EEPROM access, documents the layout
  include/web_page.hpp      # web_page (+ src/web_page.cpp): match a URI, send a page with two fields
  include/dashboard.hpp     # dashboard (+ src/dashboard.cpp, dashboard_pages.hpp): pages before the choice, 404
  include/game.hpp          # Game, the base class of the games; GameContext, GameInfo, GameEntry
  include/games/  src/games/  # the games: module (game_*), pure rules (wire_game, code_rules), pages (*_pages.hpp)
```
**Priorities**, point 4: "logic in drivers and pure classes" becomes "logic in drivers, game modules and pure classes".

**Commands**: remove `--exclude=website.hpp` from the `grep`; that file no longer exists.

## `.claude/rules/game-and-web.md`
- "The game 1 defuse code ..." add: "`/admin` and `/code` belong to game 1 and answer only while it is chosen."
- "fixed values in `main.cpp`" becomes "fixed values in the game 2 module (`game_code.cpp`, `code_rules.hpp`)".
- The bullet about the access point becomes: "Until a game is chosen the bomb has the open network `HTB-<chip id>-INFO` with
  the dashboard; after the choice the network of the game, by default `HTB-<chip id>` (ADR 0007). One client in both phases.
  The per-device 20-digit game 1 password is generated the first time game 1 is chosen and kept in EEPROM. SSID and password
  of the game are printed on the serial port at the choice and at game start so the teacher can read them."
- Add: "The dashboard is for reading only: a game is chosen with the button. Players can read it too, so it never shows a
  password, a defuse code, the wire order or the existence of `/admin` and `/code`. The owner approves its texts."
- "`PROGMEM` string literals in `website.hpp`" becomes "in `include/dashboard_pages.hpp` and `include/games/*_pages.hpp`".
- "The web pages are large (base64 images); report ..." becomes "Report the flash delta of every page change (`memory.md`)."

## `.claude/rules/concurrency.md`
- First paragraph: "every driver's `loop(now)`, then the main state machine" becomes "every shared driver's `loop(now)`, then the
  main state machine, which runs the chosen game (and with it the driver of that game)".
- Row `Wires`: "debounce of the five wires, cut events, on the rules of `WireGame`; a member of game 1 (ADR 0006)".
- Row `main.cpp`: "the state machine (`MainState`), table of games, Wi-Fi access point, web dispatcher" (no EEPROM).
- **New** sentence below the table (a game is not an `IDriver`, ADR 0005): "A game module (`Game`) has the rules, sounds, pages and
  password of one game. It does not block and does not touch the display, the countdown, the access point or the state machine."
- "`main.cpp` decides what another driver does with it" becomes "`main.cpp` or the running game decides ...".
- Web handlers: "and the state machine decides" becomes "and the state machine or the running game decides".
- After the 10 ms guideline add: "`main.cpp` warns on the serial port above 50 ms (`LoopMonitor`)."

## `.claude/rules/libraries.md`
- Table, row "Game state machine, ...": "Game state machine, table of games, Wi-Fi access point, web dispatcher".
- Table, row "Web pages and images" becomes "Web pages of a game: `firmware/include/games/game_<name>_pages.hpp`; pages of the
  bomb itself: `firmware/include/dashboard_pages.hpp`; `PROGMEM` raw string literals".
- Table, new rows: "Game module (rules, sounds and web pages of one game): a `Game` subclass in `include/games/` +
  `src/games/`" (ADR 0005) and "EEPROM: `storage`, the only code that opens it" (ADR 0006).
- "Look at what exists first: the four drivers" add "`web_page`, `storage`".
- "Instances are globals in `main.cpp` ..." add: "A driver that only one game uses is a member of that game (ADR 0006).
  The games are listed in `s_games[]`."

## `.claude/rules/memory.md`
- "Allowed in exactly these cases" add: "3. Placement `new` of the chosen game in the static buffer in `main.cpp`: once per
  power cycle, no heap (ADR 0006)."
- "No `new`/`malloc` in `loop()`, ..." add: "except case 3".
- "The web pages in `website.hpp` are the example" becomes "in `include/games/*_pages.hpp`".
- "Existing `String` use is legacy (ADR 0001) until a plan takes it up." can go: there is none left.
- EEPROM: "The layout is documented in `firmware/docs/DESIGN.md`" becomes "in `firmware/include/storage.hpp`".

## `.claude/rules/release.md`
- Version, add: "`FIRMWARE_VERSION` in `main.cpp`, printed at boot, is kept equal by hand." The example `1.2` is now `1.3`.
- "with "erase on new install"" becomes "and asks whether to erase the chip (`new_install_prompt_erase`); erasing also wipes
  the game 1 password".

- "What a push does" add: "runs the host tests (`pio test -d firmware -e native`)", before the build.

## `.claude/rules/code-style.md`
- "The legacy files mix 2, 3 and 4 spaces (ADR 0001): ..." can go: nothing is legacy any more.
- Pins "in one place (`driver.h` or a board header)" becomes "in `board.h`".
- "Add `-Wall -Wextra` to `build_flags` only through a decision (...)" becomes "`-Wall -Wextra` are on (ADR 0002)."

## Root `CLAUDE.md` and `.claude/skills/next-step`
- Root: "(The existing firmware mixes Dutch and English comments; new and rewritten code is English.)" can go: all is English.
- `next-step`, 3: "Run the host tests if a `native` environment exists and pure logic changed" becomes "Run the host tests if pure
  logic changed".

## `.claude/agents/`
- `planner.md`: "web pages in `include/website.hpp`" and "pages in `website.hpp`" become "`include/dashboard_pages.hpp` and
  `include/games/*_pages.hpp`"; "drivers in `include/*.hpp`" add "games in `include/games/`"; point 1 add "and
  which `Game` modules"; point 8, "which parts are legacy
  under ADR 0001" can go.
- `rules-reviewer.md`: the point "Legacy code under ADR 0001" can go: `firmware/CLAUDE.md` says that nothing is exempt any more.
