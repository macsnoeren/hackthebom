---
paths:
  - "firmware/**"
---

# Driver and library rules

Goal: `main.cpp` stays a readable state machine because the real logic lives in small, testable classes.

## What kind of code goes where
| Kind of code | Form |
|---|---|
| Pure logic (wire order and code, win/lose evaluation, countdown arithmetic, melodies as data) | plain C++ class or functions, **no** Arduino dependency, host-testable |
| Hardware drivers (display, buzzer, button, wires) | `IDriver` implementation in `firmware/include/<name>.hpp` (+ `firmware/src/<name>.cpp` for new code); talks to the Arduino API, holds no game decisions |
| Game module (rules, sounds and web pages of one game) | a `Game` subclass in its own folder `firmware/src/games/game<n>_<name>/`, headers and a `README.md` included (ADR 0005, ADR 0009) |
| Game state machine, table of games, Wi-Fi access point, web dispatcher | `firmware/src/main.cpp` |
| EEPROM | `storage` (`firmware/include/storage.hpp`), the only code that opens it (ADR 0006) |
| Web pages of a game | `firmware/src/games/game<n>_<name>/game_<name>_pages.hpp`, `PROGMEM` raw string literals |
| Web pages of the bomb itself (dashboard, "not found") | `firmware/include/dashboard_pages.hpp`, `PROGMEM` raw string literals |

Look at what exists first: the four drivers, `web_page`, `storage`, the Arduino/ESP8266 core and the one external
library (`robtillaart/HT16K33`), and only then write something new. New external libraries need my approval
(`platformio.ini` `lib_deps`).

## Design rules
- **Caller-owned memory.** A driver owns its own fixed-size state as members; it never allocates. Instances are
  globals in `main.cpp`, created once, listed in the `s_drivers[]` table. A driver that only one game uses
  is a member of that game (ADR 0006); a game derived from it inherits the driver (ADR 0008). The games are listed in
  `s_games[]`.
- **Configured, not branched.** Pins and timing constants are passed in or defined in one place, not hard-coded
  in method bodies in several places.
- **Small and focused.** One responsibility, public API of about 10 methods. Helpers are `private`.
- **Predictable.** No blocking, no waits (see `concurrency.md`), no `String` on the runtime path (`memory.md`).
  Errors are return codes (`uint8_t`, 0 = ok, as `IDriver` defines) or `bool`; never `abort()` or `ESP.restart()`
  from a driver.
- **Documented.** The header states what the driver controls, which pins it uses and what `loop()` does per
  iteration. Game-relevant behaviour (what counts as a mistake, when the player wins) is documented where it is
  implemented and mirrored in `firmware/docs/DESIGN.md`.
- **Testable.** Pure logic is kept free of `Arduino.h` and has a Unity suite in `firmware/test/test_<name>/`, run
  with `pio test -d firmware -e native` (ADR 0002). A new pure class in `src/` is added to the native
  `build_src_filter` in `platformio.ini`; Arduino-dependent sources never enter the host build.
- **Footprint noted.** A new or rewritten driver reports its RAM and flash cost (`memory.md`).

## The `IDriver` interface (`firmware/include/driver.h`)
`setup()`, `loop(uint32_t now)`, `reset()`, `sleep()`, `wakeup()`, each returning `uint8_t` (0 = ok). Every
driver implements all five; `reset()`, `sleep()` and `wakeup()` may be empty but then say so in a comment.
Changing the interface is an ADR.
