---
name: next-plan
description: Work out a new plan with the user through questions until it is complete, then write it to firmware/docs/plans/ as numbered steps. Only when the user runs /next-plan.
argument-hint: "<what you want to build or change>"
disable-model-invocation: true
---

# /next-plan

Goal from the user: $ARGUMENTS

You are making a plan, not code. Do not change any source file in this skill.

## 1. Understand the current state
- Use the `planner` subagent to explore the repository for this goal: which drivers, states, web routes,
  pins, EEPROM bytes and web pages are involved, and what already exists.
- Read the relevant rules in `.claude/rules/`, `firmware/CLAUDE.md` and `firmware/docs/DESIGN.md`.

## 2. Ask until the plan is clear
- Ask questions in short rounds (at most 4 per round, multiple choice where possible). Ask only what changes
  the plan: scope, game behaviour and what students may discover, footprint budget, failure behaviour, how to
  test (host test, bench, a real game session).
- Never fill hardware facts or intended game behaviour in yourself; ask for them.
- After each round, summarise in 3 to 5 lines what is now decided and what is still open.
- Stop asking when every step can be described concretely. If the user says "good enough", stop and record
  the remaining questions as open.

## 3. Check against the rules
- If the plan needs a new driver, a new state, a new dependency, a `platformio.ini` change, a rule change, a
  change to intentional game design or to the EEPROM layout: mark it in the plan and draft an ADR in
  `firmware/docs/adr/` with `Status: Proposed`. Steps that depend on it stay blocked until I accept the ADR.

## 4. Write the plan
- Create `firmware/docs/plans/NNNN-short-title.md` from `firmware/docs/plans/0000-template.md` (next free
  number).
- `Status: Draft`. Steps are small (one build-and-check cycle each), ordered, and each states the files and
  drivers it touches and how it is verified.
- Show the plan in the chat as a short summary and ask whether to set it to `Active`. Only set `Active` when
  I say so. Only one plan is `Active` at a time.
