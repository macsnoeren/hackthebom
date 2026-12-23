---
paths:
  - "firmware/**"
  - ".github/**"
  - "flasher/**"
---

# Versioning and release rules

## Version
- The firmware version is the `@version` field in the header comment of `firmware/src/main.cpp`, as
  `MAJOR.MINOR`. The workflow reads it with a regular expression and appends the GitHub run number:
  release `MAJOR.MINOR.<run>`, tag `MAJOR-MINOR.<run>`.
- Only I bump the version. Keep the `@version` line in exactly the form the regular expression expects
  (`@version    : 1.2`); do not add text after the number on that line.
- Keep the `@updates` list of a changed file in step with the change (date, initials, one line).

## What a push does (`.github/workflows/build.yml`)
On every push to any branch the workflow: tags the commit, builds the firmware with PlatformIO
(`pio run -d firmware`, PlatformIO from its `develop` branch), creates a GitHub release with `firmware.bin`,
writes `manifest.json` for esp-web-tools and deploys `flasher/index.html` plus the binary to GitHub Pages
(https://macsnoeren.github.io/hackthebom/). The page flashes the binary at offset 0 with "erase on new
install".

Consequences:
- Pushing is releasing. Never push without being asked (root `CLAUDE.md`), never push a build that has not
  been built locally without warnings.
- A change to the board, the partition/flash layout or the binary offset must be mirrored in the manifest
  generation in the workflow and is reported as a cross-sub-project change.
- The flasher page and the manifest format are fixed by esp-web-tools; changes there are a plan step.

## Local build before a change is finished
- `pio run -d firmware` must succeed without new warnings; the `RAM:` and `Flash:` lines go into the summary.
- Flashing (`pio run -d firmware -t upload`) and the serial monitor are done by me unless I ask you to.
