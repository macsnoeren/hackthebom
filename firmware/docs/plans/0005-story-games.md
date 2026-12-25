# 0005: Five games with a story

Status: Draft
Date: 2026-12-24
Related ADRs: 0010 (Proposed)

## Goal
Five new games on the current bomb, each a complete story line that ends with the wire code, to be tried by the owner.

## Scope
- In: games 4 to 8, the page `service.html` and the downloads on the website, unit tests, READMEs.
- Out: the story lines with a second ESP and with an ESP32-S3; the teacher manual (the owner); rule texts (the owner).

## Decisions
- Built at once on `dev-new-games-trial` on the owner's word, before the ADR is accepted and with this plan as Draft. Plan 0004
  is still the active one.
- The secrets go to the serial port (owner).
- `Timer` and `Buzzer` are extended (owner); no new driver.
- No debug port as part of a puzzle (owner).

## Game behaviour and the manual
Games 1, 2 and 3 do not change. The button now goes through eight games. The dashboard has five new tiles; their texts are
drafts and wait for the approval of the owner.

## Footprint budget
Estimated to the owner: 40 to 60 KB flash. Result: +24424 B flash, +1164 B RAM.

## Open questions
- Is the word of game 6 readable in a slow-motion film and unreadable by eye? `Timer::FLASH_MS` is 30 ms.
- Is the time of the PIN check of game 6 clear enough over Wi-Fi? `PinRules::CHECK_DIGIT_MS` is 120 ms.
- Is 50 minutes right for every game?

## Steps
- [x] 1. Requests of a game, `flashText`, `subtractMinutes`, `startRhythm`. 2026-12-24.
- [x] 2. The rules of the five games as pure classes, with tests. 2026-12-24: 87 host tests pass.
- [x] 3. The modules, pages, table and dashboard texts. 2026-12-24: build without warnings.
- [x] 4. The website: `service.html` in four languages and the downloads. 2026-12-24.
- [x] 5. Played from the choice to `YEAH` in an emulator on the PC, with the real firmware sources and stand-ins for the core; also a
  lost game, and games 1 and 3 again. 2026-12-24. This says nothing about Wi-Fi, memory at runtime, the display or the sound.
- [ ] 6. Bench test on the bomb, by the owner: every game once, with the serial monitor open for warnings.
- [ ] 7. The owner approves the dashboard texts and has the French and German pages read.
- [ ] 8. A session with students per game: time, hints, level.
