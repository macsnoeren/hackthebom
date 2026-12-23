# Firmware design: HackTheBom (snapshot of the current code)

Status: current code after plan 0001 (2026-12-22; the 1.2 baseline of ADR 0001 is fully migrated). This document
records what the firmware does, taken from `firmware/src/main.cpp`, `firmware/include/*.h*` and `firmware/src/*.cpp`.
It names the source of every fact; it is not a target design. Update it in the same change that changes a fact it
records.

## 1. Hardware (`include/board.h` is the source; the `src/main.cpp` header comment repeats it)
- Board `d1_mini_lite` (PlatformIO, `platformio.ini`): ESP8266, 1 MB flash, 80 KB RAM (owner, 2026-12-22).
- Passive buzzer: `D8` (`board::PIN_BUZZER`) and GND, driven with `analogWriteFreq`/`analogWrite(pin, 128)`
  (`buzzer.cpp`).
- 7-segment display: HT16K33 at I2C address `0x70` (`board::DISPLAY_I2C_ADDRESS`), `D1` SCL, `D2` SDA (passed to
  `Wire.begin`; also the variant's defaults), 400 kHz (`board::I2C_CLOCK_HZ`), 5V and GND (`timer.hpp`).
- Button: `D3` (`board::PIN_BUTTON`), `INPUT_PULLUP`, pressed = LOW (`button.cpp`, `Button::readRaw`).
- Five defuse wires (`board::PIN_WIRE_1..5`; `wires.hpp`, `stateWire`): wire 1 `A0` to 3V3, intact when
  `analogRead(A0) > 500`; wire 2 `D0` to GND with an external 100 kΩ pull-up to 3V3, intact when LOW; wires 3, 4, 5 on `D5`, `D6`, `D7`
  to GND with the internal pull-up, intact when LOW. A cut wire reads the opposite level.
- Serial console: 115200 baud (`board::SERIAL_BAUD`, `platformio.ini` `monitor_speed`).

## 2. Software structure
| File | Responsibility |
|---|---|
| `src/main.cpp` | `setup()`/`loop()`, the main state machine (`MainState`, one `static` function per state), Wi-Fi access point, web routes, EEPROM password, drivers table; everything at file scope is `static` with the `s_` prefix, values are `constexpr` constants |
| `include/board.h` | pins, display address, bus speeds, serial baud as `constexpr` in `namespace board` (plan 0001 step 3) |
| `include/driver.h` | `IDriver`: `setup()`, `loop(uint32_t now)`, `reset()`, `sleep()`, `wakeup()`, all returning `uint8_t` (0 = ok) |
| `include/countdown.hpp`, `src/countdown.cpp` | `Countdown` (pure, host-tested in `test/test_countdown/`): MM:SS arithmetic, `start(minutes)`, one `tick()` per second, stays at 00:00 |
| `include/timer.hpp` | `Timer`: display driver (texts `--:--`, `9A n`, `MM:SS`, `YEAH`, `LOSE`, blink) and the countdown on `Countdown`: one step per 1000 ms on a fixed grid, colon toggles per step, stops at 00:00 (plan 0001 step 8) |
| `include/buzzer.hpp`, `src/buzzer.cpp` | `Buzzer`: non-blocking (plan 0001 step 4): tick pulses, win tune (57 notes in `PROGMEM`), lose scale, requested beeps; functions `MUTE`, `TICK`, `LOSE`, `WIN` |
| `include/button.hpp`, `src/button.cpp` | `Button`: debounce by sampling (10 ms period, 5 equal samples), short press on release, long press after 2 s while held (plan 0001 step 7) |
| `include/wire_game.hpp`, `src/wire_game.cpp` | `WireGame` (pure, host-tested in `test/test_wire_game/`): random order (Fisher-Yates), code, cut bookkeeping, mistakes, win/lose of game 1 |
| `include/wires.hpp`, `src/wires.cpp` | `Wires`: debounce per wire (20 ms sampling, counter > 128), feeds cuts to `WireGame`, queues `CutEvent`s (CORRECT/WRONG) for `main.cpp`; `reset()` starts a game and prints the code |
| `include/website.hpp` | `index_html` (game 1), `index_html_2` (game 2), `admin_html`, `code_html` as `PROGMEM` literals |

`loop()` order (`main.cpp`): every driver's `loop(now)` in the order timer, buzzer, button, wires; then
`handleWebAttempt()` (the recorded game 2 request); then the main state machine; then, outside `GAME_1`, the
wire events are dropped (ADR 0003); then `s_server.handleClient()`. There are no tasks, timers or interrupts of our own. Time is
`uint32_t`, the width of `millis()`; drivers compare `now - mark >= interval`, which is wrap-safe (ADR 0004).
The drivers are `static` globals in `main.cpp` (`s_timer`, `s_buzzer`, `s_button`, `s_wires`); `Timer` is header-only, `Buzzer`, `Button` and `Wires` are
split into `.hpp`/`.cpp`. Drivers do not know each other: `main.cpp` takes the `Wires` cut events after the
drivers ran (`handleWireCuts`) and drives the buzzer.

## 3. Main state machine (`enum class MainState` in `main.cpp`, `s_state`)
| State | Display | Transition |
|---|---|---|
| `SELECT_GAME` | blinking, game number (1 or 2) | short press toggles game (serial `GAME: <0 or 1>`); long press -> `SELECT_TIME`, confirmation beep |
| `SELECT_TIME` | blinking, `MM:00` | short press +5 min (modulo 100, default 50); long press -> `READY`, blink off, confirmation beep |
| `READY` | time | short press starts: countdown, ticking, `wires.reset()` (fresh random order, code printed); game 2 also switches the access point to the fixed game 2 password -> `GAME_1` or `GAME_2` |
| `GAME_1` | countdown | cut events: correct -> 4 kHz beep, wrong -> 500 Hz beep and ticking at 300 ms; `wires.isWin()` -> `WIN`; time zero or `wires.isLose()` -> `LOSE` |
| `GAME_2` | countdown | web code equals the fixed game 2 code -> `WIN`; time zero or more than 3 attempts -> `LOSE` |
| `WIN` | `YEAH` | win tune, `s_endEnteredAt = now`, -> `END` |
| `LOSE` | `LOSE` | lose sequence, `s_endEnteredAt = now`, -> `END` |
| `END` | unchanged | buzzer muted once, 20 s after the WIN/LOSE transition; stays here until power cycle |

Game 1 rules (`wire_game.hpp`): five wires in a random order (1..5 without repetition); cutting the next expected
wire is correct (short high beep); any other wire is a mistake (low beep, ticking at double speed, the wire is
recorded at its position); win when all five are cut with fewer than two mistakes; lose at two mistakes.
The 4-character hex code is built from the order (3 bits per wire) and shown on `/code`. Wire cuts have an
effect only during `GAME_1` (ADR 0003): in every other state the events are read and dropped; the wires are
still sampled, so a wire cut before the start is recorded as a cut once game 1 runs, a mistake unless it is
the first wire of the fresh order (as in 1.2).

## 4. Wi-Fi and web (`main.cpp`, `website.hpp`)
- Access point: SSID `HTB-<chip id>`, channel random 1..12, hidden = no, one client maximum.
- Game 1 password: 20 random digits generated at first boot and stored in EEPROM (section 5); printed on the
  serial port at boot and at game start. Game 2 password: fixed value in `main.cpp`, set when game 2 starts.
- Routes (`ESP8266WebServer` on port 80): `/` serves `index_html`, or `index_html_2` while game 2 is selected;
  there the GET parameter `code` is the defuse attempt: the handler only copies it (at most 32 characters) into
  `s_webCode` and sets a flag; `handleWebAttempt()` runs every loop iteration before the state machine and, in
  any state, counts a non-empty attempt and sets ticking to double speed (as 1.2); `GAME_2` compares the last
  code (case-sensitive) with the fixed game 2 code; the fourth non-empty attempt loses even when correct;
  `/admin` serves `admin_html` (links to `/code`); `/code` streams `code_html` from flash with the SSID and the
  wire code at its two placeholders (`%s` and `%.4s`, filled as `snprintf` did; `sendPageWithTwoFields`, exact
  Content-Length, no RAM copy); anything
  else returns the 1.2 404 text listing URI, method and arguments (at most 32), streamed the same way. The
  pages go out with `send_P`. SSID (`s_ssid`, "HTB-<chip id>") and password (`s_password`, 20 digits) are
  fixed `char` arrays filled in `setup()`; the game 2 password and code are named constants.
- The pages contain inline base64 images; `website.hpp` is about 250 KB of flash.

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
Boot banner, "Setup <driver> Ready!" per driver (the wires print `Code: XXXX` first), SSID and password, access
point IP and channel, "Ready." (a test beep sounds); while selecting: `GAME: 0|1` on every toggle; at game start:
`Code: XXXX`, SSID and password, `GAME: n` (1 or 2); during the game: `Wire cut detected: n, correct|wrong`,
`webDefusingCode: <code>` per web request. Failures: "EEPROM commit failed!", "Driver setup failed!", "Access
point failed!".

## 7. Known deviations from the rules
None left from the 1.2 baseline (ADR 0001): plan 0001 migrated every part (2026-12-22). Accepted by the owner
as non-identical to 1.2: the switch over `MainState` has no `default` (an invalid state is unreachable with
`enum class`); an EEPROM password byte outside 0..9 reads as one digit (section 5); the 404 lists at most 32
arguments (section 4). Time marks are 0 when "not started" in `Buzzer` and `Wires`, which coincides with a real
time for one millisecond every 49.7 days (one period of delay at most; not player-visible).
