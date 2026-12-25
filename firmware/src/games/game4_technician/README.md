# Game 4: The sloppy technician

| | |
|---|---|
| Display | `9A 4` |
| For | beginners: students who start with ethical hacking |
| Group | 4 to 6 people |
| Time | about 50 minutes (estimate, not played with a group yet) |
| Prior knowledge | comfortable with computers and Wi-Fi; the first steps on a command line help |
| You need | the bomb, a laptop with Wi-Fi for the group with the tools installed beforehand, and a second device with internet for the manual: the network of the bomb has no internet |
| Subject | looking around on a network, default settings, access control |

## What it is

A technician took over the bomb and left everything on the factory settings. Participants look around on a small network
and find out what a few careless choices lead to. In the end they have to
pull out the five wires in the right order, as in [game 1, The wires](../game1_wires/README.md).

The solution is not described here: it is in the teacher manual.

## How it works

The pages, and a text console on TCP port 2323 that is open from the start of the game. One connection at a time: a new
one replaces the old one.

The wires, the sounds of the wires, won and lost and the Wi-Fi password of the bomb are those of game 1. The pages open when
the clock starts; before that they only say so. Everything secret is new at every start.

## Files

| File | Content |
|---|---|
| `game_technician.hpp`, `.cpp` | `GameTechnician`, the module: derives from `GameStory` (`../game_story.hpp`) |
| `game_technician_pages.hpp` | the pages and the texts for the dashboard |
| `service_rules.hpp`, `.cpp` | `ServiceRules`: the dialogue of the console, the reports and the session cookie; pure, tested in `test/test_service_rules/` |

The default login of the console is on the page about service of the website (`htdocs/`, four languages): a change here is
a change there too.

The reasons behind this game are in [ADR 0010](../../../docs/adr/0010-story-games.md).
