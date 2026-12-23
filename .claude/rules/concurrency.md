---
paths:
  - "firmware/**"
---

# Timing and the cooperative loop

There are no threads in this firmware. Everything runs from the Arduino `loop()` in a fixed order: every shared
driver's `loop(now)`, then the main state machine, which runs the chosen game (and with it the driver of that
game), then `server.handleClient()`. The Wi-Fi stack and the software watchdog run between iterations, so an
iteration that takes too long breaks Wi-Fi and finally resets the board.

## Few drivers, deliberately chosen
| Driver (`IDriver`) | Responsible for | Must not |
|---|---|---|
| `Timer` | the HT16K33 7-segment display and the countdown | game decisions |
| `Buzzer` | sound: ticking, win and lose tunes, beeps | game decisions |
| `Button` | debounce, short and long press detection | anything but the button |
| `Wires` | debounce of the five wires, cut events, on the rules of `WireGame`; a member of game 1, which game 3 inherits (ADR 0006, ADR 0008) | display, Wi-Fi |
| `main.cpp` | the state machine (`MainState`), table of games, Wi-Fi access point, web dispatcher | hardware details |

A game module (`Game`) has the rules, sounds, pages and password of one game. It is not an `IDriver` (ADR 0005). It
does not block and does not touch the display, the countdown, the access point or the state machine.

- **Adding, splitting or removing a driver, or changing the set of states of the main state machine, requires a
  plan step and my agreement.** Never add a driver "just for this one thing"; extend the owning driver.
- Drivers do not know each other. A driver reports what happened (for example the `Wires` cut events) and
  `main.cpp` or the running game decides what another driver does with it.

## Shape of a driver loop
`setup()` once, `loop(now)` on every iteration. A loop body does a bounded amount of work and returns:
```cpp
uint8_t loop(uint32_t now) {
  if (now - lastTick_ >= TICK_MS) {   // time-based step, never a wait
    lastTick_ = now;
    step();                           // one state transition or one unit of work
  }
  return 0;
}
```
- Everything that takes time is a state machine driven by `millis`: tunes, blinking, debounce, countdown.
- No `delay()`, no `delayMicroseconds()` above a few tens of microseconds, no busy waiting on a pin or on
  `millis()`, no `yield()` as a substitute for returning. The `Buzzer` shows the pattern: a beep is a request
  that `loop()` plays over several iterations.
- Guideline: one `loop()` iteration stays well under 10 ms, so `handleClient()` and Wi-Fi get their turn.
  `main.cpp` warns on the serial port above 50 ms (`LoopMonitor`).
- `millis()` is 32 bits and wraps after 49.7 days: store and compare time in `uint32_t`, always as
  `now - start >= interval`, never absolute times and never widened to 64 bits (ADR 0004).

## Interrupts and timers
- Prefer polling in the loop: the inputs here (button, wires) are debounced by sampling and need no ISR.
- If an ISR is unavoidable: `IRAM_ATTR`, a few lines, only sets a `volatile` flag or captures a value; no
  `Serial`, no heap, no `delay`. The owning driver acts on the flag in its loop.
- `Ticker`/`os_timer` callbacks run in the system context: same restrictions as an ISR. Not for game logic.
- `ESP.wdtDisable()` and feeding the watchdog by hand are not allowed.

## Web handlers
- A handler runs inside `handleClient()` on the same loop: short, no waits, no large stack buffers (see
  `memory.md`), no state changes that bypass the main state machine. A handler records what the client asked
  for (for example the entered code) and the state machine or the running game decides.
