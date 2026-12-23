# Plans

Larger work is planned here before it is built.

- `/next-plan <goal>` works out a plan through questions and writes `NNNN-short-title.md` from
  `0000-template.md` with `Status: Draft`.
- The project owner sets a plan to `Active`. Only one plan is active at a time.
- `/next-step` executes the first open step of the active plan, verifies it, ticks it off and stops.
- When all steps are done the plan gets `Status: Done`. Plans are kept as history.

Status flow: `Draft` -> `Active` -> `Done` (or `Dropped`).
