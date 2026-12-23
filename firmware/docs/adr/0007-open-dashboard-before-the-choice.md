# 0007: Open access point with a dashboard before a game is chosen

Status: Accepted
Date: 2026-12-23
Decided-by: Maurice Snoeren

## Context
Since 2026-12-23 the radio is off until the teacher chooses a game. The owner now wants a landing page from the moment
the bomb is switched on (planning of plan 0003): general information about this kind of escape room, and every game as a
tile. A tile opens a page with what a teacher or workshop leader can tell: an introduction, what the game is and who it
is for. It does not hold the answer. The access point has no password in this phase.

Rules involved: `game-and-web.md` (SSID, one client, and "new routes, parameters or pages are a plan step: they change
what students can discover").

## Options considered
1. Same network name in both phases, first open, then with a password. One name to remember, but phones and laptops store
   the network as open and then fail to connect, or need "forget this network", once the game has set a password.
2. A name of its own for the open phase. Devices see two different networks; the sticker of game 1 stays right.
3. No network before the choice (today). No dashboard on the device possible.

## Decision
Option 2.
- From boot until the choice: open network `HTB-<chip id>-INFO` and the web server with the dashboard. From the choice on:
  name and password of the game. One client in both phases, as today. The client loses its connection at the choice.
- Routes in the open phase, and only then: `/` (dashboard) and one fixed page per game (`/games/wires`, `/games/code`).
  Everything else is the "not found" page. Once a game is chosen only the pages of that game exist.
- The dashboard also holds a short manual of the bomb: how to choose and start a game with the button. It says that this
  network disappears at the choice.
- The pages are for reading only: no form, no parameter. **A game is still chosen with the button**, never from the web.
- Students can open these pages too. They never contain a password, a defuse code, the wire order, or the existence of
  `/admin` and `/code`. The owner approves the texts before they are built in.
- The "not found" page gets the style of the game pages. It no longer repeats the URI, method and arguments of the
  request: in HTML that would show unchecked input of the client.
- The dashboard is served in the present state `SELECT_GAME`. No main state is added; there is no ERROR state.
- The pages are sent with `Cache-Control: no-store`, because the game uses the same address (`192.168.4.1/`) afterwards.

## Consequences
- Player/teacher-visible, for the manual: a second network name before the choice, the dashboard with the short manual, the lost connection at
  the choice, the new "not found" page.
- Reverses the choice of 2026-12-23 that Wi-Fi starts only after the choice. The radio starts in `setup()` again, where
  the core waits at most 1 s.
- Flash: dashboard, game information and "not found" page, budget in plan 0003. The pages share one style text.
- Rule texts, by the owner on acceptance: `game-and-web.md` (two phases of the access point; what
  the dashboard may never show); `libraries.md` (row for the default web pages).
