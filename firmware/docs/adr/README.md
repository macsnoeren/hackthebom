# Architecture decision records (ADR)

Every decision that changes the rules, adds a driver or a main state, adds a dependency or changes
`platformio.ini`, changes the EEPROM layout, changes intentional game design, or deviates from a `CLAUDE.md`
is recorded here as one short file: `NNNN-short-title.md`, based on `0000-template.md`.

Status flow: `Proposed` -> `Accepted` (or `Rejected`) -> later `Superseded by NNNN`.

- Claude may draft an ADR with `Status: Proposed`.
- Only the project owner sets `Accepted` and updates the `CLAUDE.md` files / `.claude/` accordingly.
- An accepted ADR is not edited afterwards; a new ADR supersedes it.
