# 0004: Drivers keep time in 32 bits, as `millis()` does

Status: Accepted
Date: 2026-12-22
Decided-by: Maurice Snoeren

## Context
`IDriver::loop(uint64_t now)` (`include/driver.h`) receives `millis()`, which is a 32-bit value that wraps
after 49.7 days. The drivers store their time marks as `uint64_t` and compare `now - mark >= interval`. That
comparison is only wrap-safe when both sides have the width of `millis()`: in 64 bits, the first `now` after a
wrap is smaller than every stored mark, so `now - mark` becomes a huge number and every time condition fires on
every iteration until the mark catches up. Effects: the countdown races to 00:00 within milliseconds, the
buzzer ticks every iteration, button and wires sample every iteration. Firmware 1.2 had the same pattern; it
only shows after 49.7 days without a power cycle, while the priority is a session of 99 minutes
(`firmware/CLAUDE.md`). The ESP8266 is a 32-bit core: 64-bit members cost 4 bytes each and 64-bit arithmetic
costs code. Changing the `IDriver` interface is an ADR (`.claude/rules/libraries.md`).

## Options considered
1. Keep `uint64_t` and document the limit. No change; the wrap defect stays latent.
2. Change `IDriver::loop` to `uint32_t now` and every time mark and time parameter in the drivers to
   `uint32_t`; `main.cpp` already passes `millis()`. Comparisons `now - mark >= interval` then wrap correctly.
   Measured on a trial build (2026-12-22, after plan 0001 step 8): RAM -48 B, flash -272 B. Behaviour identical
   within the first 49.7 days; correct across a wrap. Touches `driver.h`, the four drivers and nothing in
   `main.cpp` but the type the drivers table expects (none).
3. Keep the 64-bit signature and let every driver cast: `static_cast<uint32_t>(now - mark)`. Wrap-safe, but
   the interface keeps promising a width it does not deliver; easy to forget in a new driver.

## Decision
Option 2 (owner, 2026-12-22). `IDriver::loop(uint32_t now)`; all time marks `uint32_t`; the rule text in
`.claude/rules/concurrency.md` gets "`millis()` is 32 bits: store and compare time in `uint32_t`" and
`.claude/rules/code-style.md` keeps "`millis()` arithmetic is always `now - start` on unsigned types". The
`END` state timer in `main.cpp` (`static uint32_t end_timer`) is already 32 bits.

## Consequences
- Player-visible: none within a game session. A device left on for more than 49.7 days keeps working.
- Footprint: about -48 B RAM, -272 B flash (trial build).
- Implemented as an extra step of plan 0001 (step 8a, blocked until this ADR is accepted), with build, host
  tests and a reviewer pass; `docs/DESIGN.md` section 2 notes the interface change.
- Changes by the owner on acceptance: `include/driver.h` comment is updated in the step; `.claude/rules/
  concurrency.md` and `.claude/rules/libraries.md` (interface line) by the owner.
