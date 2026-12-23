# 0001: Migrate the firmware to the design rules

Status: Done
Date: 2026-12-22
Related ADRs: 0001 (legacy baseline, Accepted: this plan takes every part out of its exemption),
0002 (warnings on, native host tests, default environment; Accepted), 0003 (wire cuts only in game 1; Accepted)

## Goal
Bring the whole firmware (version 1.2) into line with `.claude/rules/`: no blocking calls in the cooperative
loop, no `String` or large stack buffers on the runtime path, drivers that know no other driver and hold no
game decisions, pure logic that is host-tested, pins and constants in one place, English and formatted code.
The player sees and hears the same game, except for the changes the owner decided during planning (below).

## Scope
- In: `Buzzer`, `Wires`, `Button`, `Timer`, `main.cpp` (state machine, Wi-Fi, web handlers, EEPROM code),
  `driver.h` comments, a `board.h`, pure-logic classes with Unity tests, `platformio.ini` and `build.yml` for
  ADR 0002, `DESIGN.md` and `BASELINE.md` updates.
- Out: the HTML in `website.hpp` (only its header block), the routes and pages, the game 2 secrets and attempt
  rule, the EEPROM layout, the `IDriver` interface, the state set of the main state machine, the version bump,
  the flasher and the website in `htdocs/`.

## Files and drivers involved
| File / driver | What changes |
|---|---|
| firmware/platformio.ini | `default_envs`, `-Wall -Wextra`, `[env:native]` with Unity (ADR 0002) |
| .github/workflows/build.yml | `pio test -d firmware -e native` before the build (ADR 0002, cross-sub-project) |
| firmware/include/board.h (new) | `constexpr` pins, I2C address, bus speed, serial baud |
| firmware/include/driver.h | comments only: project name, parameter `now`, "intentionally empty" rule |
| firmware/include/buzzer.hpp + src/buzzer.cpp | rewritten: non-blocking beeps, tick/lose/win as `millis` sub-states, melody in `PROGMEM` |
| firmware/include/wire_game.hpp + src/wire_game.cpp (new, pure) | order, code, cut bookkeeping, win/lose; random source injected |
| firmware/include/wires.hpp + src/wires.cpp | rewritten: debounce and pins only, uses `WireGame`, cut event API, reset via `reset()`, no `Buzzer*` |
| firmware/include/button.hpp + src/button.cpp | rewritten: `millis`-based sampling, same short/long press API |
| firmware/include/countdown.hpp + src/countdown.cpp (new, pure) | minutes/seconds countdown arithmetic |
| firmware/include/timer.hpp | uses `Countdown`, exact seconds, no game decision, types, English, format (stays header-only) |
| firmware/src/main.cpp | web handlers record only; FSM decides; `String` and stack buffer removed; `s_` statics, constants, `loop()` split; English, format |
| firmware/test/test_wire_game/, test_countdown/ (new) | Unity suites for the pure classes |
| firmware/docs/DESIGN.md, BASELINE.md | facts updated per step; new baseline at the end |

## Decisions
- Behaviour identical to version 1.2 unless listed under "Game behaviour and the manual"; every other
  difference is a defect of the step.
- Game 2 quirks are reproduced exactly: attempts are counted and ticking goes to 300 ms whenever game 2 is
  selected, in any state; a correct code on the fourth non-empty attempt is a loss; the code compare is
  case-sensitive. Reason: owner, "exact behouden" for this plan.
- Wire cut events are handled only in `GAME_1` (ADR 0003). Reason: owner decision; the rest of the wire rules
  is unchanged.
- `Wires` reports a one-shot event (`NONE`, `CORRECT`, `WRONG`); `main.cpp` drives the buzzer. Reason: drivers
  know no other driver; no callbacks needed.
- Only rewritten drivers are split into `.hpp`/`.cpp` (`Buzzer`, `Wires`, `Button`); `Timer` stays header-only.
  `website.hpp` defines its `PROGMEM` arrays in the header, so it is included from `main.cpp` only.
- Pins and bus constants go to a new `include/board.h`; timing constants stay `constexpr` in the driver that
  uses them. Reason: `driver.h` stays the pure interface.
- The lose sound becomes a repeating rising scale C..B with exactly 5 ms on / 5 ms off per note; the tick is
  a 5 ms pulse every `tickerTimer` ms (600, or 300 at double speed), measured from the start of the previous
  pulse as in 1.2, so the period is unchanged. The win tune is unchanged (already non-blocking).
- `Button` samples every 10 ms and reports pressed after 5 equal samples (50 ms); the 2 s long press and the
  "short press on release, not after a long press" semantics stay. Reason: debounce must not depend on the
  loop speed, which this plan changes.
- The countdown steps on `timer += 1000` (no drift). Reason: owner, "exacter is goed".
- The 404 text stays identical and `/code` keeps its content; both are streamed from flash with an exact
  Content-Length instead of built in a buffer (owner, 2026-12-22, after step 10: 0 B RAM; the 404 lists at most
  32 arguments). The `code` argument is copied into a 32-byte buffer. Game 2 secrets stay as named constants in
  `main.cpp`. An EEPROM password byte outside 0..9 reads as one digit (owner, 2026-12-22; 1.2 never wrote one).
- Serial: the SSID/password lines, `GAME: n`, the wire order and the code stay byte-identical; other messages
  may be reworded in English; "Setup Wires Ready!" is printed at boot only.
- `random()` stays the random source: the ESP8266 core uses the hardware RNG when `randomSeed` is never
  called (checked in core 3.1.2 `WMath.cpp`); the unbounded retry loop becomes a Fisher-Yates shuffle over
  `random()`, so the distribution is unchanged.
- `-Wall -Wextra` on from step 1; legacy warnings are listed there and fixed per file in the step that
  rewrites the file. No `-Werror` in this plan.
- Formatting (`clang-format`, 2 spaces) and English comments are applied to a file in the step that rewrites
  it, never as a separate whole-file pass. `clang-format` must be installed before step 4 (owner).

## Game behaviour and the manual
Changes the player or the teacher can notice, all decided by the owner on 2026-12-22:
1. A wire cut outside game 1 no longer beeps or speeds up the ticking (ADR 0003).
2. The button reacts after 50 ms of stable contact instead of 128 loop iterations (today's latency depends on
   the loop and is unknown; it will feel the same or slightly faster).
3. The lose scale has a regular cadence (5 ms on / 5 ms off per note) instead of a loop-dependent one. The tick
   period is unchanged (corrected in step 4: it already was `tickerTimer`).
4. The countdown no longer drifts slow; over a long game it ends up to a few seconds earlier than today.
5. The game 2 code attempt is cut off at 32 characters (anything over 4 could never match).
6. Serial texts other than SSID/password, `GAME: n`, wire order and code may change; "Setup Wires Ready!" is
   printed at boot only.
7. A beep requested while another beep plays replaces it (1.2 played them one after the other). Audible only
   when two wires cross the debounce threshold in the same 20 ms sampling step (step 4, reviewer).
Everything else is identical: routes, pages, 404 content, SSID and password scheme, EEPROM, game 2 password
and code, attempt rule and its quirks, wire rules, display texts, win tune, 20 s mute in `END`, one Wi-Fi
client, random channel. The manual needs an update only for item 1 if it mentions cutting wires outside the
game.

## Footprint budget
> Result (step 11, 2026-12-22): RAM 29340 B, within budget (-780 B); flash 562255 B, over budget by 1560 B
> (`BASELINE.md` attributes it). Owner decision (2026-12-22): accepted; the table in `BASELINE.md` is the new
> baseline.

Net at the end of the plan: flash <= 560695 B and RAM <= 30120 B (`BASELINE.md`). Expected: RAM down (the
57-entry melody moves to flash, the `String` objects go), flash about equal (out-of-line methods versus removed
`String` code). Intermediate steps may grow temporarily (step 5 adds a class before step 6 uses it). Any step
over +2 KiB flash or +256 B RAM asks first (`memory.md`).

## Open questions
- Version bump to 1.3 after step 12: owner decision; the `@version` line is not touched by this plan.
- ADR 0001 is `Accepted` but `Decided-by` is empty: owner fills it in.
- Step 1 may reveal legacy warnings that cannot wait for the file's rewrite step (for example an actual bug):
  decided per case in step 1.
- Bench test checklist (step 12) to be confirmed by the owner before that step.

## Steps
- [x] 1. Build flags and default environment — files: `platformio.ini` (`[platformio] default_envs =
  d1_mini_lite`, `build_flags = -Wall -Wextra`) — blocked by ADR 0002 — verify: `pio run -d firmware` builds
  the device image only; footprint equal to `BASELINE.md`; list every warning (file:line) under this step as the
  legacy inventory; no code change.
  - 2026-12-22: done. Clean build SUCCESS with `-Wall -Wextra` (compile command verified: `-Wall -Wextra
    -std=gnu++17 -Os`), **0 warnings** in project and framework code, so the legacy inventory is empty.
    `pio run` builds `d1_mini_lite` only. Footprint RAM 30120 B / flash 560695 B: delta 0 / 0 against
    `BASELINE.md`.
- [x] 2. Native test environment and CI step — files: `platformio.ini` (`[env:native]`, `test_framework =
  unity`), `test/test_smoke/test_main.cpp` (one trivial test), `.github/workflows/build.yml` (`pio test -d
  firmware -e native` before the build) — blocked by ADR 0002 — verify: `pio test -d firmware -e native` passes
  locally; `pio run -d firmware` unchanged; workflow YAML valid (not pushed); reported as cross-sub-project.
  - 2026-12-22: done. `[env:native]` (platform native 1.2.1, Unity 2.6.1, `-Wall -Wextra`, `test_build_src = yes`
    with an allowlist `build_src_filter = -<*>`: steps 5 and 8 add their pure class, Arduino sources never
    enter the host build; reviewer finding, first version was a denylist that would break at step 4);
    `test/test_smoke/` PASSED, 0 warnings. `build.yml`: step "Host tests" before "Build firmware"
    (cross-sub-project: a failing test now fails the release; the pre-existing tag push still happens
    before the build). Device build unchanged: RAM 30120 B / flash 560695 B, delta 0 / 0.
- [x] 3. `board.h` — files: new `include/board.h`, `timer.hpp`, `buzzer.hpp`, `button.hpp`, `wires.hpp`,
  `main.cpp` (only replace literal pins, `0x70`, `400000`, `115200` by the constants; values identical),
  `driver.h` comments (project name, parameter `now`) — verify: build, footprint identical, grep finds no raw
  `D0`..`D8`/`A0` in drivers outside `board.h`; `DESIGN.md` section 1 names `board.h` as the source.
  - 2026-12-22: done. `include/board.h` (`namespace board`, `constexpr` pins, display address, I2C clock, serial
    baud); literals replaced in the four drivers and `main.cpp`, `driver.h` comments rewritten (`loop(now)`).
    Build SUCCESS, 0 warnings; no raw pin or bus literal left outside `board.h`. RAM 30120 B / flash
    560695 B: delta 0 / 0. Reviewer: behaviour provably unchanged, no findings. Notes for later steps:
    step 6 keeps `pinMode(PIN_WIRE_2, INPUT_PULLUP)` as is (GPIO16 has no internal pull-up, the call is a
    no-op, the board has the external one); step 8 may call `Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL)` so the
    documented I2C pins become load-bearing.
- [x] 4. Buzzer non-blocking — files: `include/buzzer.hpp` + new `src/buzzer.cpp` (beep request with
  frequency/on/off, tick and lose sub-states, win unchanged, melody `static const uint16_t PROGMEM`, `enum
  class`, English, formatted), `main.cpp` call sites (`beep()` -> request with the same 5/5, 100/100 ms) —
  verify: build with no warnings from these files; grep no `delay(` outside legacy files; RAM down about 228 B;
  reviewer; the sound description in this plan recorded as the acceptance criterion for step 12.
  - 2026-12-22: done. `include/buzzer.hpp` + `src/buzzer.cpp`: beep requests (5/5 and 100/100 ms as before),
    tick and lose as `millis` sub-states, win unchanged, melody and scale as `const uint16_t PROGMEM`,
    `enum class`, no global note names. `main.cpp`: 3x `beep()` -> `requestBeep()`. Build SUCCESS, 0 warnings;
    `delay(` gone from the firmware. RAM 29652 B (**-468 B**: the Buzzer object 256 -> 40 B, measured with `nm`;
    the 228 B melody initialiser and the serial literal left `.rodata`, which the ESP8266 keeps in RAM, for
    flash), flash 561015 B (+320 B, out-of-line methods; the net budget is settled in step 11). Reviewer:
    two behaviour deviations fixed (tick restarts with the low tone; first win note follows the last tick as in
    1.2), wire-beep constants named, `on()`/`off()` private, parameter guards. Accepted difference added as
    "Game behaviour" item 7. Correction to item 3: the 1.2 tick timer was set at the iteration start, before
    the blocking pulse, so the period already was `tickerTimer`; it does not change.
- [x] 5. `WireGame` pure class with tests — files: new `include/wire_game.hpp`, `src/wire_game.cpp` (order
  via Fisher-Yates with an injected random function, code, `recordCut(wire)` returning correct/wrong, mistakes,
  `isWin`, `isLose`; no `Arduino.h`), `platformio.ini` (`+<wire_game.cpp>` in the native
  `build_src_filter`, ADR 0002), `test/test_wire_game/` (order is a permutation of 1..5, code formula
  matches `createCode`, one mistake allowed, two is a loss, repeated cut of the same wire ignored, wrong wire
  stored at its position) — verify: `pio test -e native` passes; device build unchanged apart from the unused
  class (report the temporary flash delta).
  - 2026-12-22: done. `include/wire_game.hpp` + `src/wire_game.cpp` (no `Arduino.h`; `RandomFn` injected;
    `recordCut` returns CORRECT/WRONG/IGNORED; invalid wire numbers and out-of-range random values are guarded),
    `test/test_wire_game/` with 14 tests, `platformio.ini` native filter `+<wire_game.cpp>`. 15 host tests PASSED,
    0 warnings. Device: the linker drops the unused class, RAM 29652 B / flash 561015 B, delta 0 / 0.
    Reviewer: equivalent to 1.2 on every edge case; added tests for the shuffle's draws (bounds 5, 4, 3, 2)
    and one known permutation/code, the constructor gives the natural order, `NO_WIRE` named. Notes for
    step 6: adapter `randomBelow(n) = (uint8_t)random(0, n)`; feed cuts in ascending wire number as 1.2 did.
- [x] 6. Wires driver on `WireGame`, event API, ADR 0003 in `main.cpp` — files: `include/wires.hpp` + new
  `src/wires.cpp` (pins and 20 ms debounce with threshold 128 unchanged, `takeCutEvent()`, hardware in
  `setup()`, game reset in `reset()`, no `Buzzer`, no `printf`; wire order and code printed byte-identical),
  `main.cpp` (`wires.reset()` at game start, event handled in `GAME_1` only: `requestBeep` with the
  `Buzzer::WIRE_*` constants / `startTicking(FAST_TICK_PERIOD_MS)`; remove `beepCorrectWire()` and
  `beepNotCorrectWire()` from `Buzzer`) — blocked by ADR 0003 — verify: build, tests, grep no `buzzer.hpp` include in
  `wires.*`; footprint; reviewer; `DESIGN.md` sections 2, 3, 6.
  - 2026-12-22: done. `include/wires.hpp` + `src/wires.cpp`: sampling and threshold unchanged (20 ms, > 128),
    `WireGame` inside, event queue (one event per wire per game), `reset()` starts a game and prints `Code:`,
    `setup()` does the pins and one reset; no `buzzer` reference. `main.cpp`: `handleWireCuts(act)` takes the
    events every iteration, acts only in `GAME_1` (ADR 0003): correct -> 4 kHz beep, wrong -> 500 Hz beep +
    `startTicking(300)`; `wires.reset()` at game start; `wires.code()` on `/code`. `Buzzer`: `beepCorrectWire`
    and `beepNotCorrectWire` removed. Build SUCCESS, 0 warnings; 15 host tests PASSED. Reviewer: no severe
    findings; applied: format strings in flash (`printf_P`/`PSTR`), `timer` before `game` against padding,
    comment fixes. RAM 29600 B (-52 B vs step 5; -520 B vs baseline), flash 561707 B (+692 B vs step 5;
    +1012 B vs baseline, settled in step 11).
- [x] 7. Button on `millis` sampling — files: `include/button.hpp` + new `src/button.cpp` (10 ms samples,
  5 equal samples, same `isPressed()`/`isLongPressed()` one-shot semantics, 2000 ms long press, `enum class`,
  English, formatted) — verify: build, footprint, reviewer; owner notes "button feel" for step 12.
  - 2026-12-22: done. `include/button.hpp` + `src/button.cpp`: one sample per 10 ms, a changed level is
    accepted after 5 equal samples (40 to 50 ms after the contact changed, instead of 129 loop iterations);
    press state machine `RELEASED`/`PRESSED`/`LONG_PRESSED` with the 1.2 semantics (short press once at
    release, long press once after > 2000 ms held, nothing at release after a long press); `reset()` clears a
    press in progress (nobody calls it, as in 1.2); `F()` on the serial literal. `main.cpp` untouched. Build
    SUCCESS, 0 warnings; 15 host tests PASSED. Reviewer: no violations, notes applied (`reset()` hardening,
    `DESIGN.md` citation). Owner checks "button feel" in step 12. RAM 29580 B (-20 B vs step 6; -540 B vs
    baseline), flash 561803 B (+96 B vs step 6; +1108 B vs baseline, settled in step 11).
- [x] 8. `Countdown` pure class and Timer — files: new `include/countdown.hpp`, `src/countdown.cpp`
  (`start(minutes)`, `tick()` per second, `isZero()`, `minutes()`, `seconds()`), `platformio.ini`
  (`+<countdown.cpp>` in the native `build_src_filter`, ADR 0002), `test/test_countdown/`
  (50:00 -> 49:59, 0:01 -> 0:00, zero stays zero, 0 minutes is zero at once), `timer.hpp` (uses `Countdown`,
  `timer += 1000`, remove `showLose()` from `loop()` because `main.cpp` shows it in the same iteration, `uint8_t`
  types, constants for brightness/blink, remove `CONFIG`, English, formatted) — verify: tests pass; build;
  footprint; reviewer confirms display sequence unchanged.
  - 2026-12-22: done. `include/countdown.hpp` + `src/countdown.cpp` (pure; `+<countdown.cpp>` in the native
    filter), `test/test_countdown/` 10 tests. `include/timer.hpp` (header-only): `Countdown` inside, step on a
    fixed 1000 ms grid (`timer += TICK_MS`, catches up after a late iteration), colon toggles per step, stops at
    00:00; `showLose()` no longer called from `loop()` (main.cpp shows LOSE one iteration later, as 1.2
    effectively did: its FINISH tick never ran); `enum class State {IDLE, COUNTDOWN, FINISHED}`, constants
    (`BRIGHTNESS`, `DIGITS`, `BLINK_RATE`, library character codes), `showGameSelection` clamps its digit,
    `Wire.begin(board::PIN_I2C_SDA, board::PIN_I2C_SCL)`, `uint8_t` minutes. Unused `enterCountdown()` and
    `totalMinutes` dropped. `main.cpp` untouched. Display sequence verified identical against 1.2 (one game per
    boot, so the stale colon/leading-zero quirk of 1.2's first frame never showed). Build SUCCESS, 0 warnings;
    25 host tests PASSED. Reviewer: no violations; applied: `(void)seg.begin()` with reason, digit clamp,
    field order, library constants, `board.h` comment. Open note (owner): all drivers compare `uint64_t now`
    from a 32-bit `millis()`; after a wrap (49.7 days uptime) a running countdown would race to 00:00. Outside
    the 99-minute priority; a fix touches `IDriver` (ADR) and is not part of this plan. RAM 29548 B (-32 B vs
    step 7; -572 B vs baseline), flash 561903 B (+100 B vs step 7; +1208 B vs baseline, settled in step 11).
- [x] 8a. Time in 32 bits — files: `include/driver.h` (`loop(uint32_t now)`), `timer.hpp`, `buzzer.hpp` +
  `src/buzzer.cpp`, `button.hpp` + `src/button.cpp`, `wires.hpp` + `src/wires.cpp` (every time mark and time
  parameter `uint32_t`; comparisons unchanged) — blocked by ADR 0004 (Accepted 2026-12-22, trial build: RAM
  -48 B, flash -272 B) — verify: build, host tests, reviewer; `DESIGN.md` section 2.
  - 2026-12-22: done. `IDriver::loop(uint32_t now)`; every time mark and time parameter in `Timer`, `Buzzer`,
    `Button` and `Wires` is `uint32_t`; comparisons unchanged (`now - mark >= interval`, wrap-safe). `driver.h`
    comment names the width and the wrap. `main.cpp` untouched (`millis()` is 32 bits). Driver objects: Button
    20 B, Buzzer 28 B (fields reordered against padding), Timer 28 B, Wires 36 B. Build SUCCESS, 0 warnings;
    25 host tests PASSED. Reviewer: no violations; applied: comment line wrapped, `Buzzer` field order.
    Owner: `concurrency.md` (sentence on `uint32_t` time and the `loop(uint64_t now)` example) and
    `libraries.md` (interface line) per ADR 0004. RAM 29500 B (-48 B vs step 8; -620 B vs baseline),
    flash 561631 B (-272 B vs step 8; +936 B vs baseline, settled in step 11).
- [x] 9. Web handlers record, the state machine decides — files: `main.cpp` (handler for `/` stores the
  attempt into a bounded buffer and a "new attempt" flag; a helper applied every iteration before the `switch`
  counts the attempt and sets 300 ms ticking whenever game 2 is selected, exactly today's quirks; `END` timer
  as `s_endEnteredAt` set at the WIN/LOSE transition with `now - start >= 20000`) — verify: build; a written
  trace of one game 2 session (4 attempts, correct on 4th) shows the same WIN-then-LOSE result; reviewer.
  - 2026-12-22: done. `main.cpp`: `handleRoot()` only sends the page, copies `code` into `s_webCode[33]`
    (`strlcpy`, longer is cut off) and sets `s_webAttemptPending`; `handleWebAttempt()` runs every iteration
    after the drivers and before the `switch`: non-empty code -> `s_webAttempts++`, `startTicking(300)`, serial
    line as 1.2. `GAME_2`: `strcmp(s_webCode, "BC84") == 0` -> WIN, then `s_webAttempts > 3` -> LOSE (same
    order). `loop()` takes `now = millis()` once; WIN/LOSE set `s_endEnteredAt = now`; END mutes once when
    `now - s_endEnteredAt >= 20000` (`s_endMuted`). Trace, 4 attempts with the 4th correct: attempts 1..3
    count and set 300 ms ticking, no transition; attempt 4: WIN (`startWin`) then LOSE (`startLose`) in the
    same iteration, next iteration `showLose()` -> display LOSE, muted 20 s later: identical to 1.2. Only
    timing difference: ticking/serial one iteration later (sub-10 ms); mute at most one iteration + 1 ms
    earlier. Build SUCCESS, 0 warnings; 25 host tests PASSED (unchanged). Reviewer: no violations; applied:
    `DYN-ALLOC-OK` marker on `server.arg`, `(void)strlcpy` with reason, `DESIGN.md` section 2 loop order.
    Heap/blocking grep 5 (was 6). RAM 29492 B (-8 B vs step 8a; -628 B vs baseline), flash 561727 B (+96 B
    vs step 8a; +1032 B vs baseline, settled in step 11).
- [x] 10. `String` and stack buffer out of `main.cpp` — files: `main.cpp` (`s_ssid[16]`, `s_password[21]`,
  `s_code[33]`, 404 via fixed buffer and `snprintf`, `handleCode` via static buffer and `snprintf_P`,
  `send_P` for the pages, EEPROM code unchanged, `(void)` or checks on return values, game 2 secrets as named
  constants, `MAX_WEB_ATTEMPTS = 3` for the attempt rule; `s_code[33]` already exists as `s_webCode` since
  step 9) — verify: build; RAM delta reported; grep for `String` in `main.cpp` returns only core API uses
  with a comment; the SSID/password serial lines byte-identical; reviewer.
  - 2026-12-22: done. `main.cpp`: `s_ssid[16]` (`HTB-%u` of the chip id), `s_password[21]` from the unchanged
    EEPROM loops; serial lines via `Serial.printf_P` byte-identical; `softAP` and `EEPROM.commit` results
    checked (serial line on failure); `GAME2_WIFI_PASSWORD`, `GAME2_DEFUSE_CODE`, `MAX_WEB_ATTEMPTS`; pages via
    `send_P`. Deviation from the step text, within the rules: `/code` and the 404 are streamed from flash
    (`sendPageWithTwoFields`, `handleNotFound`: exact Content-Length computed first, parts sent with
    `sendContent_P`) instead of a static buffer: 0 B RAM, no truncation of the 404 beyond a 32-argument cap.
    `code_html` has `%s` and `%.4s`: the placeholder finder handles `%.<digits>s` with the precision as
    `snprintf` did; a host check against `snprintf` shows identical bytes. Not fully identical: an EEPROM
    password byte outside 0..9 (never written by 1.2) now gives one digit (`DESIGN.md` section 5). Build
    SUCCESS, 0 warnings; 25 host tests PASSED. Heap/blocking grep 0 (was 5). Reviewer: one must-fix (the
    `%.4s` placeholder, fixed and host-checked), applied: `static` helpers, named 404 pieces with `strlen_P`,
    `EEPROM.commit` check, loud fallback. Owner: Decisions line "404 ... fixed buffer" describes the old
    approach. RAM 29428 B (-64 B vs step 9; -692 B vs baseline), flash 562431 B (+704 B vs step 9; +1736 B vs
    baseline, settled in step 11).
- [x] 11. `main.cpp` structure and style, final footprint — files: `main.cpp` (`loop()` split into one
  function per state, `s_` statics, `constexpr` constants, English comments, formatted, `@updates` line),
  `website.hpp` header fields, `driver.h`, `DESIGN.md` section 7 (remove the migrated deviations, note what
  is left), `BASELINE.md` (new baseline table dated) — verify: build with 0 warnings from project files;
  net footprint within budget; full `rules-reviewer` pass over the firmware; `pio test` green.
  - 2026-12-22: done. `main.cpp` rewritten as a whole: `enum class MainState`, one `static` step function per
    state (longest function `loop()` 44 lines), `setup()` split (password, access point, web server), every
    file-scope item `static` with `s_`, named constants (EEPROM layout, channel, minutes, game indices, port),
    `F()`/`PSTR()` everywhere, English, clang-formatted; no `default` case (all enumerators handled). Serial
    lines unchanged (`GAME: n` with the 0-based index while selecting and 1-based at start, as 1.2).
    `website.hpp` and `driver.h` header fields completed, `driver.h` formatted (comments only). `DESIGN.md`
    status, sections 2, 3, 6, 7 updated; `BASELINE.md` new baseline table with attribution. Clean build
    SUCCESS, 0 warnings; 25 host tests PASSED; heap/blocking grep 0. Full reviewer pass: no must-fix;
    applied: `driver.h` style and `@updates`, `DESIGN.md` beeps/serial/loop-order clauses, two constants,
    `timer.hpp` header wrap. Footprint RAM 29340 B (-88 B vs step 10; -780 B vs baseline, within budget),
    flash 562255 B (-176 B vs step 10; +1560 B vs baseline: OVER the flash budget, see "Footprint budget";
    owner decision pending). `firmware.bin` 566400 B.
- [ ] 12. Bench test by the owner — files: none — acceptance criteria: the sound and timing descriptions in
  "Decisions" and "Game behaviour and the manual" above — verify: one complete game 1 session (correct order, one
  mistake, two mistakes) and one game 2 session (web page, 3 wrong attempts, correct on 4th, correct on 2nd),
  button feel, display texts, sounds (tick, double speed, lose scale, win tune, 20 s mute), SSID/password on
  serial, `/admin` and `/code`; results recorded under this step; the plan is `Done` when the owner signs off.
  - 2026-12-23: NOT performed: the owner does not have the device yet. The plan is closed without it by decision
    of the owner; the migrated firmware is verified by build, host tests and review only, never on hardware.
    The checks move to the bench test of plan 0002 (step 8).
