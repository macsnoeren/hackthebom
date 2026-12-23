# 0003: Wire cuts only have an effect during game 1

Status: Accepted
Date: 2026-12-22
Decided-by: Maurice Snoeren

## Context
`Wires::loop` runs in every state of the main state machine and calls the buzzer directly: a wire cut before
the game starts, during game 2 or after the game has ended gives a correct/incorrect beep and sets the ticking
to double speed (`wires.hpp`, `addWireOrderCut`). A cut made before the start is also detected as a mistake a
few seconds after the start, because the debounce counter is reset at `wires.setup()` but the wire stays cut.
Plan 0001 removes the `Buzzer*` from `Wires` (`.claude/rules/libraries.md`): `Wires` reports an event and
`main.cpp` decides. That makes the moment of decision explicit. `.claude/rules/game-and-web.md` lists the wire
rules as intentional game design, so narrowing when they apply is a game-design change and needs this ADR.

## Options considered
1. Reproduce exactly: `main.cpp` reacts to a cut event in every state. Identical to today, including the
   beeps and double-speed ticking outside game 1. Footprint equal.
2. React to cut events only in `GAME_1`; events in other states are consumed and ignored. A cut before the
   start still counts as a mistake once game 1 starts, because the wire is physically cut (unchanged). Footprint
   equal.

## Decision
Option 2 (owner, planning of plan 0001, 2026-12-22).
- `main.cpp` handles the `Wires` cut event only in state `GAME_1`: correct cut -> correct beep; wrong cut ->
  wrong beep and ticking at 300 ms, exactly the sounds and durations of today.
- In every other state the event is read and dropped, so the buzzer is not touched by wires.
- The wire rules themselves (random order, one mistake allowed, two is a loss, code on `/code`) do not change.
- Game 2 keeps its own quirks unchanged (attempts counted in any state, fourth correct attempt is a loss):
  the owner decided to reproduce those exactly in plan 0001.

## Consequences
- Player-visible: no sound from a wire cut outside game 1. The teacher manual, if it mentions this, is updated
  by the owner.
- `firmware/docs/DESIGN.md` sections 3 and 4 are updated in the step that implements this.
- `.claude/rules/game-and-web.md` wire rule gets one clause by the owner on acceptance: "wire cuts have an
  effect only during game 1".
