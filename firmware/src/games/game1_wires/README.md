# Game 1: The wires

| | |
|---|---|
| Display | `9A 1` |
| For | students of the Cyber Security minor |
| Group | 4 to 6 people |
| Time | about 50 minutes |
| Prior knowledge | comfortable with computers and Wi-Fi, familiar with hexadecimal and binary numbers |
| You need | the bomb, and a device with Wi-Fi for the group |

## What it is

Participants experience what it means to hack something as an ethical hacker. To defuse the bomb they have to pull out
the five wires in the right order. The order is random and new in every game.

The solution is not described here: it is in the teacher manual.

## Course of the game

1. The teacher chooses game 1 and the time. The bomb switches to its own protected Wi-Fi network, `HTB-<number>`. The
   password belongs to the bomb and stays the same; game 3 uses it too.
2. All five wires are plugged in. A short press starts the countdown and draws a new wire order.
3. The players investigate the bomb and its web pages and pull out the wires one by one.

| Event | What happens |
|---|---|
| right wire | short high beep |
| wrong wire | low beep, and the bomb ticks at double speed; one mistake is allowed |
| won | all five wires are out with at most one mistake |
| lost | the second mistake, or the time is over |

A wire that is not plugged in at the start counts as pulled out.

## Web pages

`/` (the start page), `/admin` and `/code`. The code on `/code` is replaced when the game starts: reload the page
after the start.

## On the serial port, for the teacher

`Code:` with the code of this game, the name and password of the Wi-Fi network, and a line for every wire that is
pulled out: right or wrong.

## Files

| File | Content |
|---|---|
| `game_wires.hpp`, `.cpp` | `GameWires`, the module: sounds, web requests, the password; owns the `Wires` driver |
| `wire_game.hpp`, `.cpp` | `WireGame`, the rules: order, code, mistakes, won or lost; tested in `test/test_wire_game/` |
| `game_wires_pages.hpp` | the three web pages and the texts for the dashboard |

The driver that reads the wires is hardware and stands with the other drivers: `include/wires.hpp`, `src/wires.cpp`.

**Game 3 builds on this game** (`GameHash` derives from `GameWires`): a change here changes game 3 too.
