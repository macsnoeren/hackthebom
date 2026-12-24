# Game 3: The hash

| | |
|---|---|
| Display | `9A 3` |
| For | students of the Cyber Security minor |
| Group | 4 to 6 people |
| Time | about 50 minutes |
| Prior knowledge | as for game 1, and they know what a hash is and can write a small program or use a cracking tool |
| You need | the bomb, and a laptop with Wi-Fi for the group, with the tools installed beforehand: the network of the bomb has no internet |

## What it is

A harder version of [game 1, The wires](../game1_wires/README.md). To defuse the bomb participants again have to pull
out the five wires in the right order, but this time they have to crack a hash first.

The solution is not described here: it is in the teacher manual.

## Difference from game 1

| | Game 1 | Game 3 |
|---|---|---|
| Page `/code` | shows the code of this game | shows a hash of that code |
| Serial port | `Code:` | `Code:` and `Hash:` |

Everything else is game 1: the course of the game, the wires, the sounds, won and lost, the pages `/` and `/admin`,
and the Wi-Fi password of the bomb.

The code, and with it the hash, is replaced when the game starts. A hash that was read before the start is useless:
reload the page after the start.

## Files

| File | Content |
|---|---|
| `game_hash.hpp`, `.cpp` | `GameHash`, the module: derives from `GameWires`, calculates the hash and answers `/code` |
| `game_hash_pages.hpp` | the page `/code` and the texts for the dashboard |

The rules are those of game 1 (`../game1_wires/wire_game.hpp`), so a change there changes this game too.

The website for the players (`htdocs/`, four languages) explains how the bomb makes the hash: a change of the hash is
a change there too. The reasons behind this game are in [ADR 0008](../../../docs/adr/0008-game-3-hashed-wire-code.md).
