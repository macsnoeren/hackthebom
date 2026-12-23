# 0002: Warnings on, native host tests, default environment

Status: Accepted
Date: 2026-12-22
Decided-by: Maurice Snoeren

## Context
`.claude/rules/code-style.md` calls a new warning a bug, but `platformio.ini` has no `build_flags`, so the
compiler runs with the framework defaults. `.claude/rules/libraries.md` asks for pure logic that is
host-testable; `firmware/test/` holds only the PlatformIO placeholder and there is no `native` environment.
Both need a change to `platformio.ini`, which `firmware/CLAUDE.md` reserves for an owner decision. Plan 0001
(migration to the design rules) needs both from its first steps. The release workflow builds with
`pio run -d firmware`, which builds every environment unless a default is set.

## Options considered
1. Leave `platformio.ini` alone: warnings stay invisible, pure logic is tested only on the bench. No change.
2. Add `-Wall -Wextra`, an `[env:native]` with Unity for host tests, and `default_envs = d1_mini_lite` so
   `pio run` keeps building only the device image; run `pio test -e native` locally and in CI before the
   release step. Device footprint unchanged (flags do not change code generation; the native environment is
   host only). Needs a host C++ compiler: present on the owner's machine (gcc 15.2), and on `ubuntu-latest`.
3. The same without CI: tests run only locally. Cheaper, but a push (which is a release) could ship code whose
   tests fail.

## Decision
Option 2.
- `platformio.ini` gets `[platformio] default_envs = d1_mini_lite`, `build_flags = -Wall -Wextra` on the
  device environment, and `[env:native]` (`platform = native`, `test_framework = unity`, same `build_flags`).
- Warnings that the flags reveal in legacy code are recorded in plan 0001 step 1 and fixed in the step that
  rewrites that file (ADR 0001). A step may not add a warning.
- `.github/workflows/build.yml` runs `pio test -d firmware -e native` before the build; a failing test fails
  the workflow and therefore the release. This is a cross-sub-project change and is reported as such.
- Unity is the test framework that PlatformIO ships; no other test dependency is added. `-Werror` is not
  enabled in this ADR; the owner may add it when the legacy warnings are gone.

## Consequences
- Device footprint: none expected; verified in step 1 of plan 0001 against `BASELINE.md`.
- Every pure-logic class in the migration gets a `test/test_<name>/` Unity suite; `pio test -e native` is part
  of the `/next-step` verification from then on.
- `firmware/CLAUDE.md` ("a native environment is a plan step", commands) and `.claude/rules/libraries.md`
  ("that environment does not exist yet") are updated by the owner when this ADR is accepted.
