---
name: next-step
description: Execute exactly one open step of the active plan in firmware/docs/plans/, verify it, tick it off and stop. Only when the user runs /next-step.
argument-hint: "[optional: plan number or step number]"
disable-model-invocation: true
---

# /next-step

Optional argument from the user: $ARGUMENTS

## 1. Pick the step
- Find the plan in `firmware/docs/plans/` with `Status: Active` (or the plan number given in the argument).
  No active plan: say so and suggest `/next-plan`. Stop.
- Take the first unchecked step (or the step number given). If it is blocked (by an ADR that is not
  `Accepted`, or by an open question): say what blocks it and stop.
- Say in one line which step you are going to do.

## 2. Do only that step
- Read the rules, `firmware/CLAUDE.md` and the parts of `firmware/docs/DESIGN.md` the step touches.
- Measure the footprint before the change: the `RAM:` and `Flash:` lines of `pio run -d firmware`.
- Implement the step and nothing more. Something else that needs doing goes into the plan as a note or a new
  step, not into this change.
- If the step turns out to need a rule change, a new driver or state, a dependency or a change to intentional
  game design: stop and ask.

## 3. Verify
- Build (`pio run -d firmware`) and fix every new warning. Run the host tests if a `native` environment exists
  and pure logic changed.
- Run `clang-format` on the lines you changed (`firmware/.clang-format`) and the blocking-call and heap grep
  from `firmware/CLAUDE.md`.
- Ask the `rules-reviewer` subagent to review the diff of this step against the rules.
- Measure the footprint again. Update `firmware/docs/DESIGN.md` if the step changed a fact it records.

## 4. Close the step
- Tick the step off in the plan and add one line under it: date, result, footprint delta.
- If it was the last step, set the plan to `Status: Done`.
- Summary in the chat: what changed, build result, footprint delta, reviewer findings, behaviour that the
  teacher manual describes and that changed, what the next step is. Do not commit, push, flash or start the
  next step unless I ask.
