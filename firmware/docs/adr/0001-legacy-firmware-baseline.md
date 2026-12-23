# 0001: The existing firmware is the baseline; rules apply per part

Status: Accepted
Date: 2026-12-22
Decided-by: Maurice Snoeren

## Context
The firmware at version 1.2 (`firmware/src/main.cpp`, `firmware/include/*.hpp`) predates the rules in
`.claude/rules/` and breaks several of them (`firmware/docs/DESIGN.md`, section 7):

- Blocking `delay()` in `Buzzer::beep()` and the lose sequence (`concurrency.md`).
- `String` on the runtime path (SSID, password, web code, 404 message) and a 1000-byte stack buffer in
  `handleCode` (`memory.md`).
- `Wires` holds a `Buzzer*`; the game 2 attempt counter lives in a web handler (`libraries.md`,
  `concurrency.md`).
- Mixed Dutch and English comments, indentation of 2, 3 and 4 spaces across files, magic numbers
  (`code-style.md`).

The device is in use in classes and the teacher manual describes its behaviour. Bringing everything into line
at once would mix a structural change with a behavioural change, with no baseline to compare against.

## Options considered
1. Rewrite to the rules in one go: one big change, no way to tell a refactoring error from a behaviour change,
   full retest of both games at once.
2. Accept the existing code as the baseline and bring it into line part by part in later plans: every step is
   small, built and compared against the previous footprint, and tested on the bench.

## Decision
Option 2.
- The existing code is the baseline. It is accepted as it is until a later plan deliberately takes up a part.
- Rules apply in full to new code and to every part that a later plan rewrites.
- Mechanical changes (moving code between files, renaming, formatting a part that is being rewritten anyway)
  must not change behaviour: display texts, sounds, timing as perceived by the player, Wi-Fi and web behaviour.
- The existing dependency `robtillaart/HT16K33` and the `d1_mini_lite` board configuration are accepted.
- Intentional game design stays as `.claude/rules/game-and-web.md` lists it; this ADR does not change the game.
- The `rules-reviewer` reports rule violations in unchanged legacy code as information, not as findings.

## Consequences
- Footprint stays equal to the baseline until a plan changes a part; every difference is explained per step.
- Each later plan that takes up a part (for example a non-blocking buzzer) brings that part into line and
  removes it from this exemption; `firmware/docs/DESIGN.md` section 7 is updated with it.
- No change to the `CLAUDE.md` files or `.claude/` is needed for this ADR; the owner records acceptance here.
