# 0008: Game 3 is game 1 with a salted hash of the wire code

Status: Accepted
Date: 2026-12-23
Decided-by: Maurice Snoeren

## Context
The owner wants a third game, "game hash", for the Cyber Security minor (planning of plan 0004, 2026-12-23): exactly
game 1, but `/code` shows a salted SHA-256 hash instead of the readable wire code. The players work out the code by brute
force and then cut the wires.

Rules and decisions involved:
- `game-and-web.md`: new pages change what students can discover; "wire cuts have an effect only during game 1".
- ADR 0003: wire cuts have an effect only in game 1.
- ADR 0006: a driver that only one game uses is a member of that game. `Wires` now gets a second user.
- ADR 0007: the dashboard has one fixed page per game and names only `/games/wires` and `/games/code`.

There are 120 possible codes (the orders of five wires) and 65536 four-digit hex values. Trying all 65536 took 0.09 s on
the owner's PC. The work for the players is therefore finding out how the hash is made, not computing time.

## Options considered
1. `GameHash` derived from `GameWires`; it overrides only `/code` and `start()`. One copy of the rules, sounds, password
   and pages `/` and `/admin`. The member `wires` of `GameWires` becomes `protected`. Trial build: +3096 B flash, +28 B RAM.
2. An independent module with its own `Wires` member and pages. No change to game 1, but a second copy of its logic, and
   either a second copy of the pages or a shared page header.
3. A switch inside game 1 (button or web page). Needs an extra selection step, so a change of the main states, or lets
   students switch the hash off.

## Decision
Proposed: option 1.
- Game 3 is the third entry of `s_games[]` ("9A 3"). Its order, code, rules, sounds, network name and stored password are
  those of game 1. Both games use the same EEPROM bytes; the layout does not change and the sticker is valid for both.
- The hash is SHA-256 over the text `<code><salt>`: the four upper-case hex characters of the code, directly followed by
  the salt. The salt is the decimal number after `HTB-` in the default access point name. It is shown as 64 lower-case hex
  characters. Example: code `388D` on `HTB-1234567` is the SHA-256 of `388D1234567`.
- `/code` of game 3 shows the network name and the hash, nothing else about the hash. `/` and `/admin` are those of game 1.
- How the hash is made is in the manual on the website, as a fictional option "hash code" that the bomb maker has switched
  on. The option does not exist on the bomb. The manual names no cracking tool and gives no command.
- The serial port prints the readable code, as in game 1, and the hash.
- The hash comes from BearSSL in the ESP8266 core. No new dependency.
- Wire cuts have an effect only during game 1 and game 3.
- The dashboard gets the page `/games/hash`, under the conditions of ADR 0007.

Intentional weaknesses, not to be "fixed": the small number of codes, the fast hash, the salt that follows from the
network name, and `/admin` and `/code` without authentication.

## Consequences
- Footprint: see option 1, plus the dashboard text; budget in plan 0004.
- Loop timing: one hash of at most 12 bytes (one SHA-256 block) per request for `/code` and one at the start.
- A change to `GameWires` now also changes game 3. That is intended.
- Extends ADR 0003 (game 3 too), ADR 0006 (`Wires` is a member of `GameWires`, which game 3 inherits) and ADR 0007 (a third
  information page). The rest of those ADRs stays.
- Rule texts, by the owner on acceptance: `game-and-web.md` (game 3 and its intentional weaknesses; wire cuts in games 1
  and 3); `concurrency.md` (`Wires` row: games 1 and 3).
- The teacher manual gets a game 3 section, written by the owner; plan 0004 delivers the facts.
