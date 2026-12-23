# 0004: Game 3, the hashed wire code

Status: Active
Date: 2026-12-23
Related ADRs: 0008 (game 3 is game 1 with a salted hash; Accepted), 0003 (wire cuts), 0005 (game modules), 0006 (games
created when chosen), 0007 (dashboard)

## Goal
A third game for the Cyber Security minor: exactly game 1, but `/code` shows a salted SHA-256 hash instead of the wire
code. The players read in the manual on the website how the bomb makes the hash, brute-force the code with a tool or a
program of their own, and cut the wires in the right order.

## Scope
- In: game module `GameHash` with its own `/code` page, its entry in the table of games and on the dashboard, a section
  about the option "hash code" in the website manual (four languages), documents.
- Out: a real option on `/admin`, changes to the rules, pages and sounds of games 1 and 2, the EEPROM layout, other hash
  algorithms, tool names or commands in the manual, the teacher manual itself (owner), the version number (owner).

## Files and drivers involved
| File / driver | What changes |
|---|---|
| firmware/include/games/game_hash.hpp + src/games/game_hash.cpp (new) | `GameHash`, derived from `GameWires` |
| firmware/include/games/game_hash_pages.hpp (new) | the `/code` page of game 3 and its dashboard texts |
| firmware/include/games/game_wires.hpp | the member `wires` becomes `protected`; no change of behaviour |
| firmware/src/main.cpp | include, type in `s_gameBuffer`, entry in `s_games[]` |
| htdocs/index.html, htdocs/en, de, fr | section "hash code" in the chapter about the admin page |
| firmware/docs/DESIGN.md, BASELINE.md | facts and footprint |
| Driver `Wires` | code unchanged |

No new driver, main state, dependency or `platformio.ini` change.

## Decisions
Decided by the owner on 2026-12-23:
- Exactly game 1, including the random wire order; only the code is shown as a salted hash. For the minor.
- Cutting the wires stays the final step.
- The option "hash code" is fictional and stands only in the manual; choosing game 3 is what "switches it on".
- SHA-256; the salt is the chip id from the network name; the text is code, then salt.
- `/code` shows only the hash; algorithm and construction are in the manual.
- The manual says how the bomb calculates the hash, without working hashcat or John commands: those give too much away.
- Built after plan 0003 is done.
- Plan approved on 2026-12-23, with the footprint budget below.
- "The manual" for the players is the website (`htdocs/`), chapter on the admin page. The teacher manual is the owner's.
- The website manual shows a worked example with its hash (`388D` on `HTB-1234567`).
- The website named the network `EscapeRoomBomb` without a password; corrected to `HTB-<number>` with the password of the
  bomb in all four languages (2026-12-23, ahead of the steps).

Proposed in this plan:
- `GameHash` derives from `GameWires`. Reason: one copy of the rules, password and pages (ADR 0008).
- The hash is calculated per request, not stored. Reason: no RAM, and it can never differ from the current code.
- The serial port shows `Code: XXXX` (as in game 1) and `Hash: <64 hex>` at the start. Reason: the teacher can help, and the
  bench test can compare the hash with a PC.
- No host-tested class of its own. Reason: the rules are in `WireGame`, which is tested; the hash is a core function that
  does not exist in the native build. Step 1 checks the text and the formatting on the PC, step 6 the real hash.

## Game behaviour and the manual
1. The button offers a third game, "9A 3". Games 1 and 2 do not change.
2. Network name and password in game 3 are those of game 1, so the sticker is valid for both.
3. As in game 1, a new code is drawn at the start. A hash read between the choice and the start is of an older code: **the
   players must open `/code` after the countdown has started.**
4. For the teacher manual (owner): the points above, how the hash is made, that the serial port shows code and hash, and
   that the cracking itself takes less than a second once the construction is understood (120 possible codes).
5. The website text is public, so players of game 1 see it too.

## Footprint budget
Trial build in a copy (2026-12-23, game and `/code` page, without dashboard texts): RAM +28 B, flash +3096 B, of which about
1.7 KiB is SHA-256 from the core.
- Whole plan: at most +4.5 KiB flash and +64 B RAM. Above the +2 KiB limit of `memory.md`: approved with this plan.
- Heap: no allocation by the game; the web server allocates as for the other pages.

## Open questions
None. The dashboard texts and the Dutch text of the manual were approved by the owner on 2026-12-23 (steps 2 and 3).

## Steps
Blocked until plan 0003 is `Done` and ADR 0008 is `Accepted`. Every firmware step: build without warnings, host tests,
`clang-format` on changed lines, blocking/heap grep, footprint, `rules-reviewer`.

- [x] 1. Game module — files: new `game_hash.hpp`/`.cpp` and `game_hash_pages.hpp` (`/code` page), `game_wires.hpp`
  (`wires` protected); not in the table yet — verify: compiled on the PC with a simulated web server and a SHA-256
  stand-in (not kept as a test): the hashed text for `388D` on `HTB-1234567` is `388D1234567`, and the page shows
  `792e83a2755f3b99027a7f05f3bc9382854f0f7d803b466a143f7471b8cb5d9f`;
  `/` and `/admin` equal to game 1; the readable code is nowhere in the answers; screenshot at phone width (64 characters
  must wrap).
  - 2026-12-23: done; all checks passed on the PC. RAM +0 B, flash +0 B (not linked until step 2). Reviewer: three small
    comment/format findings, fixed; for that the comment in `include/wires.hpp` was changed too (no code).
- [x] 2. In the table and on the dashboard — files: `game_hash_pages.hpp` (`GameInfo` texts), `game_hash.*` (`INFO`),
  `main.cpp` — blocked by the owner's approval of the texts, shown in the chat first — verify: written traces: choice of game
  3, full win, two mistakes, `/code` before and after the start; no `/admin`, `/code` or answer in the dashboard texts (grep);
  footprint within budget.
  - 2026-12-23: done; texts approved by the owner. RAM +36 B, flash +4176 B: within budget. Played on the PC with the real
    `Wires` and `WireGame` and a simulated display, web server and SHA-256: two games won, one lost at the second mistake,
    `/code` shows another hash after the start; games 1 and 2 answer the same pages as before.
- [x] 3. Manual in Dutch — files: `htdocs/index.html` (chapter "admin-pagina": the option "hash code", what it protects, how
  the bomb calculates the hash, what the salt is, the worked example with its hash) — blocked by the owner's approval of the text, shown in the chat first —
  verify: no tool names or commands; code form, order, salt and algorithm equal to `game_hash.cpp`; screenshot.
  - 2026-12-23: done; text approved by the owner. Of all 65536 codes only `388D` gives the hash of the example.
- [x] 4. Manual in English, French and German — files: `htdocs/en/index.html`, `fr/`, `de/` — verify: same facts and example
  as the Dutch text; screenshots.
  - 2026-12-23: done; not checked by a native speaker of French or German.
- [x] 5. Documents — files: `DESIGN.md` (sections 2, 3, 4, 6), `BASELINE.md`; in the chat: facts for the teacher manual and
  the rule texts of ADR 0008 for the owner — verify: reviewer checks the documents against the code.
  - 2026-12-23: done; clean build 0 warnings, 48 host tests, footprint as in step 2. Reviewer of steps 2 to 5: five small text
    findings, fixed. `flasher/README.md` and the comments in `include/storage.hpp` also say now that game 3 shares the password of game
    1. Rule texts for the owner: `0004-rule-texts.md`, applied on 2026-12-23.
- [ ] 6. Bench test by the owner — files: none — acceptance: "9A 3" can be chosen; the phone connects with the sticker of game
  1; `Hash:` on the serial port equals `/code` and equals `printf '%s' '<code><chip id>' | sha256sum` on a PC; a full game won
  and one lost with the wires; games 1 and 2 play as before; no loop warnings; free heap noted.
