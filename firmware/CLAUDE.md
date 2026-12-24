# HackTheBom firmware (PlatformIO, ESP8266, Arduino)

One firmware for the bomb: a PlatformIO project (`platformio.ini`), platform `espressif8266`, board
`d1_mini_lite` (ESP8266, 1 MB flash, 80 KB data RAM), framework Arduino, C++. One external library:
`robtillaart/HT16K33` for the 7-segment display.

Detailed rules live in `.claude/rules/` (repository root, scoped to `firmware/**`), recorded decisions in
`firmware/docs/adr/`, plans in `firmware/docs/plans/`, the facts of the current code in `firmware/docs/DESIGN.md`.
Paths are relative to the repository root.

## Baseline
- Firmware 1.2 was the baseline (ADR 0001, Accepted): it violated the hard rules and was exempt until plan 0001
  migrated it part by part (drivers, pure classes, `main.cpp`; 2026-12-22). Nothing is exempt any more; the
  differences from 1.2 that the owner accepted are listed in `docs/DESIGN.md` section 7, the footprint
  reference is the new baseline table in `docs/BASELINE.md`.
- Hardware (`include/board.h` is the one source; `docs/DESIGN.md` and the `main.cpp` header mirror it): passive
  buzzer on `D8`;
  HT16K33 7-segment display on I2C `0x70` (`D1` SCL, `D2` SDA, 400 kHz); button on `D3` (pull-up, active low);
  five defuse wires on `A0` (to 3V3), `D0` (to GND, external 100 kΩ pull-up), `D5`, `D6`, `D7` (to GND, internal
  pull-up). Anything else about the board: ask.
- Host tests, build and release run in GitHub Actions on every push (`.claude/rules/release.md`).

## Layout
```
firmware/
  platformio.ini            # environments d1_mini_lite (device) and native (host tests), build flags, lib_deps
                            #   (source of truth; ask before changing: ADR 0002 covers the current content)
  .clang-format             # formatting of new and rewritten code (2 spaces, 120 columns)
  src/main.cpp              # setup/loop, main state machine, table of games, access point, web dispatcher, @version
  include/board.h           # pins, display address, bus speeds, serial baud: the one source of hardware facts
  include/driver.h          # IDriver interface: setup, loop(now), reset, sleep, wakeup
  include/timer.hpp         # Timer driver: display and countdown on Countdown, fixed 1000 ms grid; header-only
  include/buzzer.hpp        # Buzzer driver (+ src/buzzer.cpp): ticking, tunes, requested beeps; non-blocking
  include/button.hpp        # Button driver (+ src/button.cpp): 10 ms sampling debounce, short and long press
  include/wires.hpp         # Wires driver (+ src/wires.cpp): debounce, feeds WireGame, cut events; owned by game 1, inherited by game 3
  include/countdown.hpp     # Countdown (+ src/countdown.cpp): pure MM:SS arithmetic, host-tested
  include/loop_monitor.hpp  # LoopMonitor (+ src/loop_monitor.cpp): pure, when to warn about a slow loop, host-tested
  include/storage.hpp       # storage (+ src/storage.cpp): the only EEPROM access, documents the layout
  include/web_page.hpp      # web_page (+ src/web_page.cpp): match a URI, send a page with two fields
  include/dashboard.hpp     # dashboard (+ src/dashboard.cpp, dashboard_pages.hpp): pages before the choice, 404
  include/game.hpp          # Game, the base class of the games; GameContext, GameInfo, GameEntry
  src/games/                # the games, one folder per game (ADR 0009): game1_wires, game2_code, game3_hash; each with its
                            #   module (game_*), pure rules (wire_game, code_rules), pages (*_pages.hpp) and README.md
                            #   (public: no solutions)
  test/                     # Unity host tests, `pio test -e native`: test_<name>/ per pure class (ADR 0002)
  docs/DESIGN.md            # facts of the current firmware: hardware, structure, states, web, EEPROM
  docs/adr/  docs/plans/    # decisions and plans
```

## Working agreements (on top of the root `CLAUDE.md`)
- Never invent hardware facts (pins, pull-ups, display address, flash size) or game behaviour. Read
  `docs/DESIGN.md`, the code or ask.
- Ask before changing `platformio.ini`, the `@version` line, the EEPROM layout or anything listed as
  intentional game design in `.claude/rules/game-and-web.md`, and state the impact.
- I flash, monitor and run game sessions myself unless I explicitly ask you to.

## Priorities (in case of conflict, in this order)
1. Correctness and robustness: a game session of up to 99 minutes without a hang, reset or missed input
2. The game as designed (the puzzle, its intentional weaknesses, what the manual describes)
3. Small memory footprint (flash, RAM, heap) and no heap fragmentation
4. Readability: thin `main.cpp`, logic in drivers, game modules and pure classes
5. Performance

## Hard rules (summary; details in `.claude/rules/`)
- **Memory:** static allocation by default; `PROGMEM` for constant data; no `String` and no `new`/`malloc` on
  the runtime path in new code; the exception is marked `// DYN-ALLOC-OK: <reason>`. No local buffers over
  128 bytes, no recursion, no VLAs. (`memory.md`)
- **Loop:** everything is a `millis()`-driven state machine inside the one cooperative `loop()`. No `delay()`,
  no busy waiting. **Never add a driver or a main state on your own**; that is a plan step. (`concurrency.md`)
- **Drivers:** `IDriver` classes own their state, hold no game decisions, know no other driver; pure logic is
  host-testable. (`libraries.md`)
- **Game and web:** intentional weaknesses are requirements; client input is untrusted; new routes are a plan
  step; the manual is never decrypted. (`game-and-web.md`)
- **Release:** the `@version` line format is fixed; a push is a release. (`release.md`)
- **Style:** Arduino conventions plus selected JPL "Power of 10" and BARR-C rules; a new warning is a bug.
  (`code-style.md`)

## Commands
```
pio run -d firmware                               # build; the RAM: and Flash: lines at the end are the footprint
pio test -d firmware -e native                    # Unity host tests of the pure classes (ADR 0002)
pio run -d firmware -t clean                      # clean build directory (firmware/.pio, git-ignored)
pio run -d firmware -t upload [--upload-port /dev/ttyUSB0]   # flash (owner)
pio device monitor -d firmware                    # serial monitor, 115200 baud (owner)
clang-format -i <files>                           # only on lines you changed (firmware/.clang-format)
grep -nE '\bdelay\s*\(|\bString\b|\bnew\b|\b(malloc|calloc|realloc|strdup)\s*\(' \
  firmware/src firmware/include -r | grep -v 'DYN-ALLOC-OK'   # blocking calls and heap use
```
PlatformIO Core is installed by the PlatformIO IDE extension at `~/.platformio/penv/bin/pio`; put that directory on
the path or call it with the full path. The `espressif8266` platform and toolchain are already downloaded. CI
installs PlatformIO from its `develop` branch; the local clean build (`firmware/docs/BASELINE.md`) is the reference
for warnings and footprint.

## How to work
1. Read the relevant rules and `docs/DESIGN.md` before writing code.
2. Build after every substantive change and fix all new warnings; run the host tests when pure logic changed.
3. Finish with a short summary: what changed, footprint delta (flash, RAM), any `DYN-ALLOC-OK` exceptions,
   changes to game behaviour that the teacher manual describes, and open questions.
4. Larger work goes through `/next-plan` (make a plan) and `/next-step` (execute one step at a time).
