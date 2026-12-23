# Firmware design: HackTheBom (snapshot of the current code)

Status: current code after plan 0002 step 7 (2026-12-23; game modules, ADR 0005; the 1.2 baseline of ADR 0001 was
fully migrated by plan 0001). This document
records what the firmware does, taken from `firmware/src/main.cpp`, `firmware/include/**/*.h*` and `firmware/src/**/*.cpp`.
It names the source of every fact; it is not a target design. Update it in the same change that changes a fact it
records.

## 1. Hardware (`include/board.h` is the source; the `src/main.cpp` header comment repeats it)
- Board `d1_mini_lite` (PlatformIO, `platformio.ini`): ESP8266, 1 MB flash, 80 KB RAM (owner, 2026-12-22).
- Passive buzzer: `D8` (`board::PIN_BUZZER`) and GND, driven with `analogWriteFreq`/`analogWrite(pin, 128)`
  (`buzzer.cpp`).
- 7-segment display: HT16K33 at I2C address `0x70` (`board::DISPLAY_I2C_ADDRESS`), `D1` SCL, `D2` SDA (passed to
  `Wire.begin`; also the variant's defaults), 400 kHz (`board::I2C_CLOCK_HZ`), 5V and GND (`timer.hpp`).
- Button: `D3` (`board::PIN_BUTTON`), `INPUT_PULLUP`, pressed = LOW (`button.cpp`, `Button::readRaw`).
- Five defuse wires (`board::PIN_WIRE_1..5`; `wires.cpp`, `Wires::isWireIntact`): wire 1 `A0` to 3V3, intact when
  `analogRead(A0) > 500`; wire 2 `D0` to GND with an external 100 kΩ pull-up to 3V3, intact when LOW; wires 3, 4, 5 on `D5`, `D6`, `D7`
  to GND with the internal pull-up, intact when LOW. A cut wire reads the opposite level.
- Serial console: 115200 baud (`board::SERIAL_BAUD`, `platformio.ini` `monitor_speed`).

## 2. Software structure
| File | Responsibility |
|---|---|
| `src/main.cpp` | `setup()`/`loop()`, the main state machine (`MainState`, one `static` function per state), Wi-Fi access point, web dispatcher and 404, EEPROM password, tables of drivers (`s_drivers[]`) and games (`s_games[]`); everything at file scope is `static` with the `s_` prefix, values are `constexpr` constants |
| `include/board.h` | pins, display address, bus speeds, serial baud as `constexpr` in `namespace board` (plan 0001 step 3) |
| `include/driver.h` | `IDriver`: `setup()`, `loop(uint32_t now)`, `reset()`, `sleep()`, `wakeup()`, all returning `uint8_t` (0 = ok) |
| `include/game.hpp` | `Game`: base class of the game modules (ADR 0005) with overridable defaults: `setup()`, `start()`, `run(now)`, `check(timeOver)`, `handleWeb(server)`, `accessPointPassword()`; `isWon()`/`isLost()` are mandatory. Base of `GameWires` and `GameCode`; `main.cpp` calls the selected one |
| `include/web_page.hpp`, `src/web_page.cpp` | `web_page::sendPageWithTwoFields`: streams a PROGMEM page with two `%s`/`%.<n>s` fields filled in; `web_page::isUri`: matches the request URI with a flash text |
| `include/countdown.hpp`, `src/countdown.cpp` | `Countdown` (pure, host-tested in `test/test_countdown/`): MM:SS arithmetic, `start(minutes)`, one `tick()` per second, stays at 00:00 |
| `include/timer.hpp` | `Timer`: display driver (texts `--:--`, `9A n`, `MM:SS`, `YEAH`, `LOSE`, blink) and the countdown on `Countdown`: one step per 1000 ms on a fixed grid, colon toggles per step, stops at 00:00 (plan 0001 step 8) |
| `include/buzzer.hpp`, `src/buzzer.cpp` | `Buzzer`: non-blocking (plan 0001 step 4): tick pulses, win tune (57 notes in `PROGMEM`), lose scale, requested beeps; functions `MUTE`, `TICK`, `LOSE`, `WIN` |
| `include/button.hpp`, `src/button.cpp` | `Button`: debounce by sampling (10 ms period, 5 equal samples), short press on release, long press after 2 s while held (plan 0001 step 7) |
| `include/games/wire_game.hpp`, `src/games/wire_game.cpp` | `WireGame` (pure, host-tested in `test/test_wire_game/`): random order (Fisher-Yates), code, cut bookkeeping, mistakes, win/lose of game 1 |
| `include/games/game_wires.hpp`, `src/games/game_wires.cpp` | `GameWires`: game 1 as a `Game` module: beeps and double speed per wire cut, win/lose from `Wires`, pages `/`, `/admin`, `/code`. |
| `include/games/game_code.hpp`, `src/games/game_code.cpp` | `GameCode`: game 2 as a `Game` module on `CodeRules`: records the `code` argument of `/` (at most 32 characters), applies it in `run()` with double speed per attempt, fixed Wi-Fi password |
| `include/games/code_rules.hpp`, `src/games/code_rules.cpp` | `CodeRules` (pure, host-tested in `test/test_code_rules/`): fixed code, attempts and win/lose of game 2, used by `GameCode` |
| `include/wires.hpp`, `src/wires.cpp` | `Wires`: debounce per wire (20 ms sampling, counter > 128), feeds cuts to `WireGame`, queues `CutEvent`s (CORRECT/WRONG) for `GameWires`; `reset()` starts a game and prints the code |
| `include/games/game_wires_pages.hpp` | pages of game 1 as `PROGMEM` literals: `index_html`, `admin_html`, `code_html`; definitions, included by `src/games/game_wires.cpp` only |
| `include/games/game_code_pages.hpp` | page of game 2 as a `PROGMEM` literal: `index_html_2`; definition, included by `src/games/game_code.cpp` only |

`loop()` order (`main.cpp`): every driver's `loop(now)` in the order timer, buzzer, button, wires; then
the main state machine, which in `GAME` calls `run(now)` and `check(timeOver)` of the selected game; then
`s_server.handleClient()`. There are no tasks, timers or interrupts of our own. Time is
`uint32_t`, the width of `millis()`; drivers compare `now - mark >= interval`, which is wrap-safe (ADR 0004).
The drivers are `static` globals in `main.cpp` (`s_timer`, `s_buzzer`, `s_button`, `s_wires`); `Timer` is header-only, `Buzzer`, `Button` and `Wires` are
split into `.hpp`/`.cpp`. Drivers do not know each other: the game module takes the `Wires` cut events after
the drivers ran (`GameWires::run`) and drives the buzzer. The games
are `static` globals in `main.cpp` too (`s_gameWires`, `s_gameCode`) and get the drivers they use through their
constructor.

## 3. Main state machine (`enum class MainState` in `main.cpp`, `s_state`)
| State | Display | Transition |
|---|---|---|
| `SELECT_GAME` | blinking, game number (1 or 2) | short press selects the next game of `s_games[]` (serial `GAME: <0 or 1>`); long press starts the access point and web server for the chosen game -> `SELECT_TIME`, confirmation beep |
| `SELECT_TIME` | blinking, `MM:00` | short press +5 min (modulo 100, default 50); long press -> `READY`, blink off, confirmation beep |
| `READY` | time | short press starts: countdown, ticking, `start()` of the selected game -> `GAME` |
| `GAME` | countdown | `run(now)`, then `check(timeOver)` of the selected game: WON -> win tune, `WIN`; LOST -> lose sequence, `LOSE`. The default `check()` puts a loss or time zero before a win in the same iteration |
| `WIN` | `YEAH` | `s_endEnteredAt = now`, -> `END` |
| `LOSE` | `LOSE` | `s_endEnteredAt = now`, -> `END` |
| `END` | unchanged | buzzer muted once, 20 s after the WIN/LOSE transition; stays here until power cycle |

Game 1 (`GameWires`): `start()` draws a fresh wire order (`wires.reset()`, code printed); `run()` turns cut events into
sound: correct -> 4 kHz beep, wrong -> 500 Hz beep and ticking at 300 ms. Rules (`games/wire_game.hpp`):
five wires in a random order (1..5 without repetition); cutting the next expected wire is correct (short high beep); any other wire is a mistake (low beep, ticking at double speed, the wire is
recorded at its position); win when all five are cut with fewer than two mistakes; lose at two mistakes.
The 4-character hex code is built from the order (3 bits per wire) and shown on `/code`. Wire cuts have an
effect only while game 1 runs (ADR 0003): only `GameWires::run()` reads the events, and `start()` clears them; the wires are
still sampled, so a wire cut before the start is recorded as a cut once game 1 runs, a mistake unless it is
the first wire of the fresh order (as in 1.2).

Game 2 (`GameCode`, rules in `code_rules.hpp`): `start()` clears the attempts and a code sent before; `run()` applies a
recorded request: a non-empty code is an attempt and sets the ticking to 300 ms; win when the code equals the fixed
game 2 code (case-sensitive) within 3 attempts; the fourth attempt loses, also when its code is right.

## 4. Wi-Fi and web (`main.cpp`, `web_page.cpp`, `include/games/*_pages.hpp`)
- The access point and the web server start once, when the teacher confirms the game (`startNetwork()`); before that
  the radio is off. The core waits at most 1 s for the radio, before the countdown runs.
- Access point: SSID `HTB-<chip id>`, channel random 1..12, hidden = no, one client maximum.
- Game 1 password: 20 random digits generated at first boot and stored in EEPROM (section 5); printed on the
  serial port at boot and at game start. Game 2 password: fixed value in `game_code.cpp`. The access point
  gets the password of the chosen game from its start on and keeps it until the power cycle.
- Requests (`ESP8266WebServer` on port 80): no routes are registered; every request goes to `handleRequest()`
  (`onNotFound`), which asks the chosen game (`handleWeb`), in every state after the choice. Not answered -> the 1.2 404 text
  listing URI, method and arguments (at most 32), streamed from flash with an exact Content-Length.
- Pages of game 1, only while game 1 is selected: `/` serves `index_html`; `/admin` serves `admin_html` (links to
  `/code`); `/code` streams `code_html` with the SSID and the wire code at its two placeholders (`%s` and `%.4s`,
  filled as `snprintf` did; `web_page::sendPageWithTwoFields`, exact Content-Length, no RAM copy).
- Page of game 2, only while game 2 is selected: `/` serves `index_html_2`; its GET parameter `code` is the defuse
  attempt: `handleWeb` only copies it (at most 32 characters) and sets a flag, `GameCode::run()` applies it while the
  game runs. `/admin` and `/code` give the 404.
- The pages go out with `send_P`. SSID (`s_ssid`, "HTB-<chip id>") and password (`s_password`, 20 digits) are fixed
  `char` arrays filled in `setup()`.
- All pages share one design, animated with CSS and inline SVG, without scripts; they stop moving when the browser asks
  for reduced motion. The three pages of game 1 are 11.5 KB together; `/` shows the bomb as an SVG. The page of game 2
  is 5 KB: the bomb is the form itself, its display is the large `code` field on top of the page. The field does not
  tell the length of the code.

## 5. EEPROM layout (`main.cpp`, `EEPROM.begin(512)`)
| Byte | Content |
|---|---|
| 0 | marker `0x55`: a password has been stored |
| 1..20 | the 20 password digits, one digit (0..9) per byte |
| 21..511 | unused |
The password is written once (first boot without the marker) and only read afterwards. Reading maps every byte
to one digit (`byte % 10`); 1.2 printed a byte outside 0..9 as a multi-digit number, which its own write path
never produces.

## 6. Serial output
Boot line with the firmware version (`FIRMWARE_VERSION` in `main.cpp`), "Setup <driver> Ready!" per driver (the wires print `Code: XXXX` first), SSID and password,
"Ready." (a test beep sounds); while selecting: `GAME: 0|1` on every toggle; when the game is chosen: access point IP
and channel; at game start:
`Code: XXXX` (game 1 only), SSID and password, `GAME: n` (1 or 2); in any state, once per wire since boot or the
last game 1 start: `Wire cut detected: n, correct|wrong`; `webDefusingCode: <code>` per request to `/` while game 2 runs. Failures: "EEPROM commit failed!", "Driver setup failed!", "Access
point failed!", "Page without two placeholders sent as it is!".

## 7. Known deviations from the rules
None left from the 1.2 baseline (ADR 0001): plan 0001 migrated every part (2026-12-22). Accepted by the owner
as non-identical to 1.2: the switch over `MainState` has no `default` (an invalid state is unreachable with
`enum class`); an EEPROM password byte outside 0..9 reads as one digit (section 5); the 404 lists at most 32
arguments (section 4). Time marks are 0 when "not started" in `Buzzer` and `Wires`, which coincides with a real
time for one millisecond every 49.7 days (one period of delay at most; not player-visible).
Plan 0002 changed what the player or teacher can notice on purpose; the list is in
`docs/plans/0002-game-modules.md`, "Game behaviour and the manual".

## 8. How to add a game
A game is a module: a `Game` subclass (`include/game.hpp`) in its own files. The selection, time, countdown, win/lose
display and sounds, access point and 404 come from `main.cpp` and need no change. A game is new game design with new
pages: it starts with a plan (`/next-plan`) and the owner's decisions (`.claude/rules/game-and-web.md`).

1. Rules: a pure class `include/games/<rules>.hpp` + `src/games/<rules>.cpp` without `Arduino.h` (example:
   `CodeRules`), with a suite in `test/test_<rules>/` and `+<games/<rules>.cpp>` in the native `build_src_filter` of
   `platformio.ini` (owner's approval).
2. Pages, if any: `PROGMEM` literals in `include/games/game_<name>_pages.hpp`, with names no other game uses (they
   are global). Included by the module's `.cpp` only.
3. Module: `include/games/game_<name>.hpp` + `src/games/game_<name>.cpp`:
```cpp
class GameExample : public Game {
public:
  explicit GameExample(Buzzer &buzzer);         // references to the drivers it uses
  void start() override;                        // clear what is left of earlier input
  void run(uint32_t now) override;              // one bounded unit of work, no waiting
  bool isWon() const override;                  // mandatory
  bool isLost() const override;                 // mandatory; time over is handled by check()
  bool handleWeb(ESP8266WebServer &server) override; // true when the request was answered
private:
  Buzzer &buzzer;
};
```
   Override only what the game needs. `check(timeOver)` only for another verdict than "loss or time over goes before a
   win"; `accessPointPassword()` only for a password of its own (8 to 63 characters: with a wrong length the core
   refuses our settings, the radio is then on with settings that are not ours, and serial shows "Access point failed!"; an empty text makes it open); `setup()` for one-time preparation at boot.
4. Table: in `main.cpp` an include, a `static` instance and an entry in `s_games[]`. The position in the table is the
   number on the display ("9A n"); at most 9 games.
5. Check: `handleWeb()` runs from the moment the game is chosen, also before the start and after the end: only record
   there and act in `run()`. Match pages with `web_page::isUri(server, PSTR("/..."))` (comparing with `F()` makes a
   temporary `String`); `web_page::sendPageWithTwoFields` fills in two fields. Bound every client input (`strlcpy`)
   and mark the `server.arg()` line `// DYN-ALLOC-OK: <reason>`. Build without warnings, run
   `pio test -d firmware -e native`. Report the footprint against `docs/BASELINE.md`,
   update sections 2 to 4 and 6 of this document, and list what the teacher manual must say.
