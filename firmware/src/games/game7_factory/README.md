# Game 7: The factory under pressure

| | |
|---|---|
| Display | `9A 7` |
| For | students of the Cyber Security minor, or of a course with industrial automation |
| Group | 4 to 6 people |
| Time | about 50 minutes (estimate, not played with a group yet) |
| Prior knowledge | they can use a command line or write a small program, and know binary and hexadecimal numbers |
| You need | the bomb, a laptop with Wi-Fi for the group with the tools installed beforehand, and a second device with internet for the manual: the network of the bomb has no internet. A Modbus tool or library is needed |
| Subject | security and safety of industrial systems (OT) |

## What it is

The bomb is connected to a chemical plant. Participants take over an industrial controller, and learn that in a factory you
have to think before you switch something. In the end they have to
pull out the five wires in the right order, as in [game 1, The wires](../game1_wires/README.md).

The solution is not described here: it is in the teacher manual.

## How it works

One page to look at, and Modbus/TCP on port 502, open from the start of the game. One connection at a time: a new one
replaces the old one. A trip of the safety system costs five minutes; with less time left the game is lost.

The wires, the sounds of the wires, won and lost and the Wi-Fi password of the bomb are those of game 1. The pages open when
the clock starts; before that they only say so. Everything secret is new at every start.

## Files

| File | Content |
|---|---|
| `game_factory.hpp`, `.cpp` | `GameFactory`, the module: derives from `GameStory` (`../game_story.hpp`) |
| `game_factory_pages.hpp` | the pages and the texts for the dashboard |
| `plant.hpp`, `.cpp` | `Plant`: the vessel, the safety system and the registers; pure, tested in `test/test_plant/` |
| `modbus.hpp`, `.cpp` | `Modbus`: the protocol, functions 1, 3, 4, 5 and 6; pure, tested in `test/test_plant/` |

The register table is on the page about service of the website (`htdocs/`, four languages): a change here is a change there
too.

The reasons behind this game are in [ADR 0010](../../../docs/adr/0010-story-games.md).
