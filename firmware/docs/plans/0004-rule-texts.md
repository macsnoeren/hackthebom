# Rule texts for the owner (plan 0004 step 5)

Proposals for the `CLAUDE.md` files and `.claude/`, which only the owner changes. They bring the texts in line with ADR 0008
(Accepted) and the code after plan 0004. Nothing here is a new rule, except where it says **new**.

**Applied on 2026-12-23**, on the instruction of the owner.

## `.claude/rules/game-and-web.md`
Replace the first bullet, about the defuse code of game 1, by:
```
- The defuse code of games 1 and 3 is the wire order. Game 1 shows it on the `/code` page (reached from `/admin`) of
  the device's own access point; game 3 shows only a salted SHA-256 hash of it there (ADR 0008). The `/admin` and
  `/code` pages have no authentication. They answer only while game 1 or 3 is chosen.
- Game 3 is weak on purpose: few possible codes, a fast hash and a salt that follows from the network name. `/code` does
  not say how the hash is made. The manual on the website does, as the fictional option "hash code", without the name of a
  cracking tool or a command. The serial port prints the code and the hash.
```
In the bullet about the networks: "The per-device 20-digit game 1 password is generated the first time game 1 is chosen and
kept in EEPROM." becomes "The per-device 20-digit password of games 1 and 3 is generated the first time one of them is chosen
and kept in EEPROM."

In the bullet about the wire logic: "only during game 1 (ADR 0003)" becomes "only during games 1 and 3 (ADR 0003, ADR 0008)".

**New**, under "The manual":
```
- The website (`htdocs/`, four languages) is the manual of the players. It explains how game 3 makes its hash: a change of
  the hash is a change there too.
```

## `.claude/rules/concurrency.md`
Table, row `Wires`: "a member of game 1 (ADR 0006)" becomes "a member of game 1, which game 3 inherits (ADR 0006, ADR 0008)".

## `.claude/rules/libraries.md`
"A driver that only one game uses is a member of that game (ADR 0006)." becomes "A driver that only one game uses is a member
of that game (ADR 0006); a game derived from it inherits the driver (ADR 0008)."

## `.claude/rules/release.md`
"erasing also wipes the game 1 password" becomes "erasing also wipes the password of games 1 and 3".

## `firmware/CLAUDE.md`
Layout, line `include/wires.hpp`: "owned by game 1" becomes "owned by game 1, inherited by game 3".

## `.claude/agents/rules-reviewer.md`
Add "the salted hash of game 3" to the list of intentional game design.
