# Firmware design: HackTheBom (snapshot of the current code)

Status: current code after plan 0004 step 5 (2026-12-24; game modules, ADR 0005, one folder per game, ADR 0009; storage, ADR 0006; the 1.2 baseline
of ADR 0001 was fully migrated by plan 0001). This document records what the firmware does, taken from `firmware/src/main.cpp`, `firmware/include/**/*.h*` and `firmware/src/**/*.cpp`.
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
| `src/main.cpp` | `setup()`/`loop()`, the main state machine (`MainState`; `stepState()` with a `static` step function per state that has work, `enterState()`), Wi-Fi access point, web dispatcher, the default access point name, tables of drivers (`s_drivers[]`) and games (`s_games[]`); everything at file scope is `static` with the `s_` prefix, values are `constexpr` constants |
| `include/board.h` | pins, display address, bus speeds, serial baud as `constexpr` in `namespace board` (plan 0001 step 3) |
| `include/driver.h` | `IDriver`: `setup()`, `loop(uint32_t now)`, `reset()`, `sleep()`, `wakeup()`, all returning `uint8_t` (0 = ok) |
| `include/game.hpp` | `Game`: base class of the game modules (ADR 0005) with overridable defaults: `setup()`, `start()`, `run(now)`, `check(timeOver)`, `handleWeb(server)`, `accessPointName()`, `accessPointPassword()`; `isWon()`/`isLost()` are mandatory. `GameContext`: what all games share. `GameInfo`: what the dashboard tells about a game (address, title, summary, page), one constant `INFO` per game class. `GameEntry`: a row of the table of games. Base of `GameWires` (and through it `GameHash`) and `GameCode`; `main.cpp` calls the selected one |
| `include/web_page.hpp`, `src/web_page.cpp` | `web_page::sendPageWithTwoFields`: streams a PROGMEM page with two `%s`/`%.<n>s` fields filled in; `web_page::isUri`: matches the request URI with a flash text |
| `include/countdown.hpp`, `src/countdown.cpp` | `Countdown` (pure, host-tested in `test/test_countdown/`): MM:SS arithmetic, `start(minutes)`, one `tick()` per second, `subtractMinutes()` for a penalty, stays at 00:00 |
| `include/timer.hpp` | `Timer`: display driver (texts `--:--`, `9A n`, `MM:SS`, `YEAH`, `LOSE`, blink) and the countdown on `Countdown`: one step per 1000 ms on a fixed grid, colon toggles per step, stops at 00:00 (plan 0001 step 8); `flashText()` shows a word for 30 ms and `subtractMinutes()` takes time off (ADR 0010) |
| `include/buzzer.hpp`, `src/buzzer.cpp` | `Buzzer`: non-blocking (plan 0001 step 4): tick pulses, win tune (57 notes in `PROGMEM`), lose scale, requested beeps, `startRhythm()` for a ticking that carries 16 bits (ADR 0010); functions `MUTE`, `TICK`, `LOSE`, `WIN` |
| `include/button.hpp`, `src/button.cpp` | `Button`: debounce by sampling (10 ms period, 5 equal samples), short press on release, long press after 2 s while held (plan 0001 step 7) |
| `src/games/game1_wires/wire_game.hpp`, `src/games/game1_wires/wire_game.cpp` | `WireGame` (pure, host-tested in `test/test_wire_game/`): random order (Fisher-Yates), code, cut bookkeeping, mistakes, win/lose of games 1 and 3 |
| `src/games/game1_wires/game_wires.hpp`, `src/games/game1_wires/game_wires.cpp` | `GameWires`: game 1 as a `Game` module: owns the `Wires` driver and the password of the bomb (`storage`), a beep per wire cut, double speed after a wrong one, win/lose from `Wires`, pages `/`, `/admin`, `/code`. |
| `src/games/game3_hash/game_hash.hpp`, `src/games/game3_hash/game_hash.cpp` | `GameHash`: game 3 (ADR 0008), derived from `GameWires`, whose member `wires` is `protected` for it: `/code` shows a salted SHA-256 hash of the wire code (`writeHash()`, on BearSSL of the core, calculated per request), `start()` prints it as well; everything else is game 1 |
| `src/games/game2_code/game_code.hpp`, `src/games/game2_code/game_code.cpp` | `GameCode`: game 2 as a `Game` module on `CodeRules`: records the `code` argument of `/` (at most 32 characters), applies it in `run()` with double speed per attempt, fixed Wi-Fi password |
| `src/games/game2_code/code_rules.hpp`, `src/games/game2_code/code_rules.cpp` | `CodeRules` (pure, host-tested in `test/test_code_rules/`): fixed code, attempts and win/lose of game 2, used by `GameCode` |
| `src/games/game_story.hpp`, `src/games/game_story.cpp` | `GameStory`: base of games 4 to 8 (ADR 0010), derived from `GameWires`: the pages open at the start, one page style, the page with the wire code |
| `src/games/game4_technician/` | `GameTechnician` on `ServiceRules` (pure, `test/test_service_rules/`): console on TCP 2323, `/report`, `/panel` |
| `src/games/game5_vault/` | `GameVault` on `VaultRules` (pure, `test/test_vault_rules/`): `/robots.txt`, `/backup/users.txt`, `/login`, `/vault` |
| `src/games/game6_whisper/` | `GameWhisper` on `PinRules` (pure, `test/test_pin_rules/`): the flashed name, the late answer, the rhythm |
| `src/games/game7_factory/` | `GameFactory` on `Plant` and `Modbus` (pure, `test/test_plant/`): Modbus/TCP on port 502 |
| `src/games/game8_update/` | `GameUpdate` on `SettingsFile` (pure, `test/test_settings_file/`): the hidden update page |
| `include/wires.hpp`, `src/wires.cpp` | `Wires`: debounce per wire (20 ms sampling, counter > 128), feeds cuts to `WireGame`, queues `CutEvent`s (CORRECT/WRONG) for `GameWires`; `reset()` starts a game and prints the code |
| `include/storage.hpp`, `src/storage.cpp` | `storage`: the only code that uses the EEPROM; the header documents the layout; loads and saves the password of games 1 and 3 |
| `include/loop_monitor.hpp`, `src/loop_monitor.cpp` | `LoopMonitor` (pure, host-tested in `test/test_loop_monitor/`): finds iterations of `loop()` above 50 ms, at most one warning per 10 s |
| `include/dashboard.hpp`, `src/dashboard.cpp` | `dashboard`: the pages that belong to no game (ADR 0007): `handleWeb()` for the dashboard and the information page per game, until the choice, and `sendNotFound()` |
| `include/bomb_picture.hpp`, `src/bomb_picture.cpp` | `bomb_picture`: the bomb as SVG, once in flash, shown on the dashboard and on `/` of games 1 and 3 |
| `include/dashboard_pages.hpp` | `page_head` (shared style), the dashboard, what the information pages share (story, house rules) and `not_found_html` as `PROGMEM` literals; definitions, included by `src/dashboard.cpp` only |
| `src/games/game1_wires/game_wires_pages.hpp` | pages of game 1 as `PROGMEM` literals: `index_html_begin`, `index_html_end`, `admin_html`, `code_html`, and its texts for the dashboard (`wires_info_*`); definitions, included by `src/games/game1_wires/game_wires.cpp` only |
| `src/games/game3_hash/game_hash_pages.hpp` | page `/code` of game 3 as a `PROGMEM` literal: `code_hash_html`, and its texts for the dashboard (`hash_info_*`); definitions, included by `src/games/game3_hash/game_hash.cpp` only |
| `src/games/game2_code/game_code_pages.hpp` | page of game 2 as a `PROGMEM` literal: `index_html_2`, and its texts for the dashboard (`code_info_*`); definitions, included by `src/games/game2_code/game_code.cpp` only |

`loop()` order (`main.cpp`): every driver's `loop(now)` in the order timer, buzzer, button; then
the main state machine, which in `GAME` calls `run(now)` and `check(timeOver)` of the selected game; then
`s_server.handleClient()`. At the end `LoopMonitor` gets the times of the iteration; above 50 ms (guideline: 10 ms) the
serial port gives a warning with the longest iteration and the part of the web server in it. There are no tasks, timers or interrupts of our own. Time is
`uint32_t`, the width of `millis()`; drivers compare `now - mark >= interval`, which is wrap-safe (ADR 0004).
The drivers are `static` globals in `main.cpp` (`s_timer`, `s_buzzer`, `s_button`), except `Wires`, a member of `GameWires` that runs in `GameWires::run()`; `Timer` is header-only, `Buzzer`, `Button` and `Wires` are
split into `.hpp`/`.cpp`. Drivers do not know each other: `GameWires::run` lets `Wires` sample, takes its cut events and
drives the buzzer. The games
are not created at boot: at the choice `chooseGame()` constructs the selected one in `s_gameBuffer`, a `static` buffer as
large as the largest game (placement `new`, no heap; ADR 0006), and calls its `setup()`; `s_game` points to it until the
power cycle. `s_games[]` holds one row per game: its create function and its `INFO` for the dashboard. A game gets what all games share through
its constructor: a `GameContext` with the buzzer and the default access point name.

## 3. Main state machine (`enum class MainState` in `main.cpp`, `s_state`)
Every iteration `stepState(now)` does the work of the state and returns the next state; only `loop()` changes
`s_state`. When the state changes, `enterState()` does once what belongs to the new state: display, sound, creating
the game and switching the access point at `SELECT_TIME`, starting it at `GAME`.

| State | Display | Transition |
|---|---|---|
| `SELECT_GAME` | blinking, game number (1 to 8) | short press selects the next game of `s_games[]` (serial `GAME: <0 to 7>`); the open access point with the dashboard is on; long press -> `SELECT_TIME`; on entering, `chooseGame()` creates and sets up the chosen game and switches the access point to it, confirmation beep |
| `SELECT_TIME` | blinking, `MM:00` | short press +5 min (modulo 100, default 50); long press -> `READY`, blink off, confirmation beep |
| `READY` | time | short press starts: countdown, ticking, `start()` of the selected game -> `GAME` |
| `GAME` | countdown | `run(now)`, the requests `takeFlashText()` and `takePenaltyMinutes()`, then `check(timeOver)` of the selected game: WON -> `WIN`; LOST -> `LOSE`. The default `check()` puts a loss or time zero before a win in the same iteration |
| `WIN` | `YEAH` | win tune starts on entering; the next iteration -> `END` |
| `LOSE` | `LOSE` | lose sequence starts on entering; the next iteration -> `END` |
| `END` | unchanged | `s_endEnteredAt = now` on entering; buzzer muted once, 20 s later; stays here until power cycle |

Game 1 (`GameWires`): `start()` draws a fresh wire order (`wires.reset()`, code printed); `run()` turns cut events into
sound: correct -> 4 kHz beep, wrong -> 500 Hz beep and ticking at 300 ms. Rules (`games/game1_wires/wire_game.hpp`):
five wires in a random order (1..5 without repetition); cutting the next expected wire is correct (short high beep); any other wire is a mistake (low beep, ticking at double speed, the wire is
recorded at its position); win when all five are cut with fewer than two mistakes; lose at two mistakes.
The 4-character hex code is built from the order (3 bits per wire) and shown on `/code`. Wire cuts have an
effect only while game 1 or 3 runs (ADR 0003, ADR 0008): the wires are sampled only in `GameWires::run()`, and `start()` clears the
counters. A wire that is already cut at the start is recorded as a cut about 2.6 s later, a mistake unless it is the
first wire of the fresh order (as in 1.2).

Game 3 (`GameHash`, ADR 0008) is game 1 in everything but `/code`: rules, sounds, wire order, code, password and the pages `/` and
`/admin` come from `GameWires`. The hash is the SHA-256 of the text `<code><salt>`: the four upper-case hex characters of
the code, directly followed by the decimal chip id behind `HTB-` in the default access point name; written as 64 lower-case hex
characters. Example: `388D` on `HTB-1234567` is the SHA-256 of `388D1234567`,
`792e83a2755f3b99027a7f05f3bc9382854f0f7d803b466a143f7471b8cb5d9f`. As in game 1 the start draws a new code, so a hash read
before the start is of an older code. The manual on the website (`htdocs/`, chapter on the admin page, four languages) tells the
players how the hash is made, as a fictional option "hash code": a change of the hash is a change there too.

Game 2 (`GameCode`, rules in `code_rules.hpp`): `start()` clears the attempts and a code sent before; `run()` applies a
recorded request: a non-empty code is an attempt and sets the ticking to 300 ms; win when the code equals the fixed
game 2 code (case-sensitive) within 3 attempts; the fourth attempt loses, also when its code is right.

Games 4 to 8 (`GameStory`, ADR 0010, proposed) have the wires, sounds, mistakes and password of game 1; `start()` also draws the secrets of the
game. The way to the code differs:
- 4: a report that is not in the list of the console leads to `/panel`, which shows the code when the cookie `session` decodes to a text with
  `role=admin`.
- 5: SHA-256 of salt + password in `/backup/users.txt`; the password is one of 6 words and one of 4 years. The vault opens with the next number of
  `x = (a * x + c) mod 65537`. A wrong password closes the login for 10 s, three wrong numbers the vault for 60 s.
- 6: every 5 s the display shows the name for 30 ms, until the login. A PIN check takes 40 ms and 120 ms more per right digit from the left. After
  the login the ticking carries the 16 bits of the code, the highest first: 400 ms is 0, 800 ms is 1 (half of that after a mistake),
  2400 ms between two rounds.
- 7: pressure 800 kPa, pump 80 %, valve 30 % at the start; one step per 500 ms. The register of the code is filled in maintenance mode, which is
  allowed below 100 kPa. Switched on above it: the plant starts again and 5 minutes go off the clock. Registers and coils: `plant.hpp`.
- 8: two settings files of 105 bytes with the same key stream. An update is accepted with the right CRC32 and serial number; `show_code=1` opens
  the code.

## 4. Wi-Fi and web (`main.cpp`, `web_page.cpp`, `dashboard.cpp`, `include/dashboard_pages.hpp`, `src/games/*/*_pages.hpp`)
- The access point has two phases (ADR 0007). From boot until the choice (`startDashboard()`, in `setup()`): open network
  `HTB-<chip id>-INFO` with the dashboard; the core waits there at most 1 s for the radio. At the choice (`chooseGame()`) the
  running access point gets the name and password of the game, without that wait; the client has to connect again.
- Both phases: address 192.168.4.1, the same channel (random 1..12), hidden = no, one client maximum. The web server
  starts once, in `setup()`, and keeps running.
- In the second phase name and password come from the chosen game (`accessPointName()`, default `HTB-<chip id>`; `accessPointPassword()`,
  default empty = open network), are printed on the serial port at the choice and at the game start, and stay until the
  power cycle. Games 1 and 3 share one password: 20 random digits generated the first time one of them is chosen and stored in EEPROM (section 5). Game 2: fixed value in
  `game_code.cpp`.
- Requests (`ESP8266WebServer` on port 80): no routes are registered; every request goes to `handleRequest()`
  (`onNotFound`), which asks the dashboard until the choice (`dashboard::handleWeb`) and after it only the chosen game
  (`Game::handleWeb`), in every state. Not answered -> status 404 with
  the "not found" page (`dashboard::sendNotFound`): two parts from flash with an exact Content-Length, nothing of the request
  in it, not kept by the browser (`Cache-Control: no-store`).
- Dashboard, only until the choice: `/` has
  general information, a tile per game and a short manual of the button; `/games/wires`, `/games/code`, `/games/hash` and, since ADR 0010, `/games/technician`, `/games/vault`, `/games/whisper`, `/games/factory` and `/games/update` tell the workshop
  leader what the game is, followed by the story and house rules that all games share. Tiles come from the `GameInfo` of the
  games, in the order of the button; the style counts their numbers. Sent like the "not found" page. The texts were approved
  by the owner on 2026-12-23; players can read them too, so they hold no password, code, wire order, `/admin` or `/code`. The texts of games 4 to 8 are drafts and wait for approval.
- Pages of game 1, while game 1 is selected (`/` and `/admin` in game 3 too, see below): `/` serves `index_html_begin`, `bomb_picture` and `index_html_end`; `/admin` serves `admin_html` (links to
  `/code`); `/code` streams `code_html` with the SSID and the wire code at its two placeholders (`%s` and `%.4s`,
  filled as `snprintf` did; `web_page::sendPageWithTwoFields`, exact Content-Length, no RAM copy).
- Pages of game 3, only while game 3 is selected: `/` and `/admin` are those of game 1; `/code` streams `code_hash_html` with
  the SSID and the hash at its two placeholders. It does not say how the hash is made. No authentication, as in game 1.
- Page of game 2, only while game 2 is selected: `/` serves `index_html_2`; its GET parameter `code` is the defuse
  attempt: `handleWeb` only copies it (at most 32 characters) and sets a flag, `GameCode::run()` applies it while the
  game runs. `/admin` and `/code` give the "not found" page.
- `/admin` of game 1 and `/` of game 2 go out with `send_P`, the other pages are streamed in parts from flash. The default SSID (`s_ssid`, filled at boot) and the password of games 1 and 3
  (`GameWires::password`, filled at the choice) are fixed `char` arrays.
- The pages of the games share one design with the dashboard, animated with CSS and inline SVG, without scripts; they stop moving when the browser asks
  for reduced motion. The three pages of game 1 are 11.5 KB together; `/` shows the bomb as an SVG. The page of game 2
  is 5 KB: the bomb is the form itself, its display is the large `code` field on top of the page. The field does not
  tell the length of the code.
- Pages of games 4 to 8, only while that game is selected: see section 2 for the addresses. Before the start every address gives "Not yet". They are
  sent in parts with chunked encoding (`GameStory::beginPage`). The core keeps the `Cookie` header (`collectHeaders`, once at boot).
- Other ports: game 4 listens on TCP 2323, game 7 on TCP 502, from the start of the game until the power cycle. One connection each; a new one replaces
  the old one. The console closes a connection that is silent for 5 minutes.

## 5. EEPROM (`include/storage.hpp`)
The layout is documented in `include/storage.hpp`, the one place for it (ADR 0006). Only `storage` opens the EEPROM, per
call, and closes it again, so its 512 B copy is on the heap only during the call. The password of games 1 and 3 is written once
(the first choice of one of them without the marker) and only read afterwards. Reading maps every byte to one digit (`byte % 10`); 1.2
printed a byte outside 0..9 as a multi-digit number, which its own write path never produces.

## 6. Serial output
Boot line with the firmware version (`FIRMWARE_VERSION` in `main.cpp`), "Setup <driver> Ready!" per driver, the open access point (`HTB-<chip id>-INFO (open network)`), its IP and channel, "Ready." (a test beep sounds); while selecting: `GAME: 0|1|2` on every toggle; when the
game is chosen: for games 1 and 3 `Code: XXXX` (replaced at the start) and "Setup Wires Ready!", then SSID and password of that game, access point IP and channel; at game start:
`Code: XXXX` (games 1 and 3), `Hash: <64 hex characters>` (game 3 only), for games 4 to 8 `Code:` and their own secrets (`Hidden report:`, `Password:`, `Vault number:`, `User:`, `PIN:`, `Serial number:`), SSID and password, `GAME: n` (1 to 8); while game 1 or 3 runs, once per
wire: `Wire cut detected: n, correct|wrong`; `webDefusingCode: <code>` per request to `/` while game 2 runs. Failures: "EEPROM commit failed!", "Driver setup failed!", "Access
point failed!", "WARNING: loop took <n> ms, of which the web server <m> ms" (more than 50 ms, at most once per 10 s, with the
longest since the previous warning), "Page without two placeholders sent as it is!".

## 7. Known deviations from the rules
None left from the 1.2 baseline (ADR 0001): plan 0001 migrated every part (2026-12-22). Accepted by the owner
as non-identical to 1.2: the switch over `MainState` has no `default` (an invalid state is unreachable with
`enum class`); an EEPROM password byte outside 0..9 reads as one digit (section 5). Time marks are 0 when "not started" in `Buzzer` and `Wires`, which coincides with a real
time for one millisecond every 49.7 days (one period of delay at most; not player-visible).
Plan 0002 changed what the player or teacher can notice on purpose; the list is in
`docs/plans/0002-game-modules.md`, "Game behaviour and the manual". The same section of
`docs/plans/0003-dashboard-and-game-ownership.md` lists the changes of plan 0003, and that of
`docs/plans/0004-game-3-hash.md` those of plan 0004, and that of `docs/plans/0005-story-games.md` those of plan 0005.

## 8. How to add a game
A game is a module: a `Game` subclass (`include/game.hpp`) in its own folder `src/games/game<n>_<name>/`, where `<n>` is the
number on the display (ADR 0009). The selection, time, countdown, win/lose
display and sounds, access point, dashboard and "not found" page come from `main.cpp` and `dashboard` and need no change. A game is new game design with new
pages: it starts with a plan (`/next-plan`) and the owner's decisions (`.claude/rules/game-and-web.md`).

1. Rules: a pure class `<rules>.hpp` + `<rules>.cpp` in that folder, without `Arduino.h` (example:
   `CodeRules`), with a suite in `test/test_<rules>/` and `+<games/game<n>_<name>/<rules>.cpp>` in the native `build_src_filter` of
   `platformio.ini` (owner's approval).
2. Pages, if any: `PROGMEM` literals in `game_<name>_pages.hpp`, with names no other game uses (they
   are global). Included by the module's `.cpp` only. Also here: the four texts of `GameInfo` for the dashboard, approved by
   the owner; players can read them.
3. Module: `game_<name>.hpp` + `game_<name>.cpp`, and a `README.md` like those of the other games (public: no solution, code or
   password), with a row in `src/games/README.md`:
```cpp
class GameExample : public Game {
public:
  static const GameInfo INFO;                   // for the dashboard: address, title, summary, page
  explicit GameExample(const GameContext &context); // passes it to Game(context): context.buzzer, ...
  void start() override;                        // clear what is left of earlier input
  void run(uint32_t now) override;              // one bounded unit of work, no waiting
  bool isWon() const override;                  // mandatory
  bool isLost() const override;                 // mandatory; time over is handled by check()
  bool handleWeb(ESP8266WebServer &server) override; // true when the request was answered
private:
  // its rules, its state and a driver that only this game uses
};
// in the .cpp, with the texts of item 2:
const GameInfo GameExample::INFO = {example_info_uri, example_info_title, example_info_summary, example_info_html};
```
   Override only what the game needs. `check(timeOver)` only for another verdict than "loss or time over goes before a
   win"; `accessPointPassword()` for a password (default: none, an open network; 8 to 63 characters: with a wrong length the core
   refuses the switch: the open network of the dashboard then stays on, with the pages of the game, and serial shows "Access point failed!"); `accessPointName()` only for another name than
   `HTB-<chip id>`; `setup()` for one-time preparation at the choice
   (hardware, EEPROM), not the constructor.
4. Table: in `main.cpp` an include, the type in `s_gameBuffer` and `gameEntry<GameExample>()` in `s_games[]`; a game that is
   missing in the buffer and too large for it does not build. Nothing is created before the choice. The position in the table is the
   number on the display ("9A n"); at most 9 games.
5. Check: `handleWeb()` runs from the moment the game is chosen, also before the start and after the end: only record
   there and act in `run()`. Match pages with `web_page::isUri(server, PSTR("/..."))` (comparing with `F()` makes a
   temporary `String`); `web_page::sendPageWithTwoFields` fills in two fields. Bound every client input (`strlcpy`)
   and mark the `server.arg()` line `// DYN-ALLOC-OK: <reason>`. Build without warnings, run
   `pio test -d firmware -e native`. A game never blocks: play it with the serial monitor open and explain every
   "WARNING: loop took": the choice of a game or a page to a slow client can be the cause, `run()` may not. Report the footprint against `docs/BASELINE.md`,
   update sections 2 to 4 and 6 of this document, and list what the teacher manual must say.
