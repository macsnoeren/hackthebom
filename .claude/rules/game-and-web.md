---
paths:
  - "firmware/**"
---

# Game design, Wi-Fi and web rules

HackTheBom is a teaching device. Some of its weaknesses are the puzzle: students are supposed to find and use
them. A "security fix" can silently break a lesson, and the teacher manual (`documentation/`, encrypted)
describes the game as it is.

## Intentional game design: never change without asking
- The game 1 defuse code is the wire order; it is shown on the `/code` page (reached from `/admin`) of the
  device's own access point. The `/admin` and `/code` pages have no authentication.
- The game 2 Wi-Fi password and the game 2 defuse code are fixed values in `main.cpp`; the number of allowed
  code attempts and the "double speed" ticking after a wrong attempt are part of the game.
- The access point SSID is `HTB-<chip id>`; the per-device 20-digit game 1 password is generated once and kept
  in EEPROM; the access point allows one client. SSID and password are printed on the serial port at boot and
  at game start so the teacher can read them.
- The wire logic: five wires, a random order per game, one mistake allowed, two mistakes is a loss; wrong wire
  doubles the ticking speed. Wire cuts have an effect only during game 1 (ADR 0003). The display texts, the
  melodies and the 20-second mute after the end are part of the experience.

Treat all of these as requirements, not as bugs. If a change touches one of them, or you think one should
change: stop, say which one and why, and wait for my decision. A change here is also a change to the manual;
report it as such.

## Wi-Fi and web
- The device is an isolated access point without internet; the web UI is served from `PROGMEM` string
  literals in `website.hpp`. Keep it that way: no external scripts, fonts or CDNs in the pages.
- Input from the client (`server.arg(...)`) is untrusted: bound its length, never pass it to `printf`-style
  formatting as the format string, never let it select a file or a pointer.
- The web pages are large (base64 images); report the flash delta of every page change (`memory.md`).
- New routes, parameters or pages are a plan step: they change what students can discover.

## The manual
- `documentation/*.md.enc` is the encrypted teacher manual. Never decrypt it or read a decrypted copy
  (root `CLAUDE.md`). When a firmware change alters what the manual describes, list the affected behaviour in
  the summary so I can update the manual myself.
