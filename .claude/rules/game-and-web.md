---
paths:
  - "firmware/**"
---

# Game design, Wi-Fi and web rules

HackTheBom is a teaching device. Some of its weaknesses are the puzzle: students are supposed to find and use
them. A "security fix" can silently break a lesson, and the teacher manual (`documentation/`, encrypted)
describes the game as it is.

## Intentional game design: never change without asking
- The defuse code of games 1 and 3 is the wire order. Game 1 shows it on the `/code` page (reached from `/admin`) of
  the device's own access point; game 3 shows only a salted SHA-256 hash of it there (ADR 0008). The `/admin` and
  `/code` pages have no authentication. They answer only while game 1 or 3 is chosen.
- Game 3 is weak on purpose: few possible codes, a fast hash and a salt that follows from the network name. `/code` does
  not say how the hash is made. The manual on the website does, as the fictional option "hash code", without the name of a
  cracking tool or a command. The serial port prints the code and the hash.
- The game 2 Wi-Fi password and the game 2 defuse code are fixed values in the game 2 module
  (`game_code.cpp`, `code_rules.hpp`); the number of allowed code attempts and the "double speed"
  ticking after a wrong attempt are part of the game.
- Until a game is chosen the bomb has the open network `HTB-<chip id>-INFO` with the dashboard; after the choice
  the network of the game, by default `HTB-<chip id>` (ADR 0007). One client in both phases. The per-device
  20-digit password of games 1 and 3 is generated the first time one of them is chosen and kept in EEPROM. SSID and
  password of the game are printed on the serial port at the choice and at game start so the teacher can read them.
- The dashboard is for reading only: a game is chosen with the button. Players can read it too, so it never shows
  a password, a defuse code, the wire order or the existence of `/admin` and `/code`. I approve its texts.
- The wire logic: five wires, a random order per game, one mistake allowed, two mistakes is a loss; wrong wire
  doubles the ticking speed. Wire cuts have an effect only during games 1 and 3 (ADR 0003, ADR 0008). The
  display texts, the melodies and the 20-second mute after the end are part of the experience.

Treat all of these as requirements, not as bugs. If a change touches one of them, or you think one should
change: stop, say which one and why, and wait for my decision. A change here is also a change to the manual;
report it as such.

## Wi-Fi and web
- The device is an isolated access point without internet; the web UI is served from `PROGMEM` string
  literals in `include/dashboard_pages.hpp` and `include/games/*_pages.hpp`. Keep it that way: no external
  scripts, fonts or CDNs in the pages.
- Input from the client (`server.arg(...)`) is untrusted: bound its length, never pass it to `printf`-style
  formatting as the format string, never let it select a file or a pointer.
- Report the flash delta of every page change (`memory.md`).
- New routes, parameters or pages are a plan step: they change what students can discover.

## The manual
- `documentation/*.md.enc` is the encrypted teacher manual. Never decrypt it or read a decrypted copy
  (root `CLAUDE.md`). When a firmware change alters what the manual describes, list the affected behaviour in
  the summary so I can update the manual myself.
- The website (`htdocs/`, four languages) is the manual of the players. It explains how game 3 makes its hash: a change of
  the hash is a change there too.
