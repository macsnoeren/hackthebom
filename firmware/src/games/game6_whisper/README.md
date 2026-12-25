# Game 6: The bomb that talks too much

| | |
|---|---|
| Display | `9A 6` |
| For | students of the Cyber Security minor |
| Group | 4 to 6 people |
| Time | about 50 minutes (estimate, not played with a group yet) |
| Prior knowledge | they can write a small program that sends web requests, and know binary and hexadecimal numbers |
| You need | the bomb, a laptop with Wi-Fi for the group, phones that film in slow motion and record sound, and a quiet room |
| Subject | side channels |

## What it is

The software of this bomb has no holes, but the bomb itself gives a lot away. Participants use their eyes, their ears and
a stopwatch. In the end they have to
pull out the five wires in the right order, as in [game 1, The wires](../game1_wires/README.md).

The solution is not described here: it is in the teacher manual.

## How it works

The pages, the display and the ticking. This is the only game that asks `main.cpp` for the display and that changes the
ticking before a mistake. An answer that is late on purpose does not wait: `run()` sends it when it is time.

The wires, the sounds of the wires, won and lost and the Wi-Fi password of the bomb are those of game 1. The pages open when
the clock starts; before that they only say so. Everything secret is new at every start.

## Files

| File | Content |
|---|---|
| `game_whisper.hpp`, `.cpp` | `GameWhisper`, the module: derives from `GameStory` (`../game_story.hpp`) |
| `game_whisper_pages.hpp` | the pages and the texts for the dashboard |
| `pin_rules.hpp`, `.cpp` | `PinRules`: the name, the PIN and how long the check takes; pure, tested in `test/test_pin_rules/` |

The website has no information about this game.

The reasons behind this game are in [ADR 0010](../../../docs/adr/0010-story-games.md).
