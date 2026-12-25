# Game 8: The forged update

| | |
|---|---|
| Display | `9A 8` |
| For | students of the Cyber Security minor who want a challenge |
| Group | 4 to 6 people |
| Time | about 50 minutes (estimate, not played with a group yet) |
| Prior knowledge | they can write a small program that works with bytes, and know what encryption and a checksum are |
| You need | the bomb, a laptop with Wi-Fi for the group with the tools installed beforehand, and a second device with internet for the manual: the network of the bomb has no internet |
| Subject | encryption, checksums and signatures |

## What it is

The bomb accepts new settings, but only from its manufacturer. Participants find out how the bomb decides who that is. In the end they have to
pull out the five wires in the right order, as in [game 1, The wires](../game1_wires/README.md).

The solution is not described here: it is in the teacher manual.

## How it works

Only pages.

The wires, the sounds of the wires, won and lost and the Wi-Fi password of the bomb are those of game 1. The pages open when
the clock starts; before that they only say so. Everything secret is new at every start.

## Files

| File | Content |
|---|---|
| `game_update.hpp`, `.cpp` | `GameUpdate`, the module: derives from `GameStory` (`../game_story.hpp`) |
| `game_update_pages.hpp` | the pages and the texts for the dashboard |
| `settings_file.hpp`, `.cpp` | `SettingsFile`: the file, its checksum and its encryption; pure, tested in `test/test_settings_file/` |

The players download two files from the website (`htdocs/downloads/`): `default.cfg` must stay byte for byte equal to what
`SettingsFile::write()` makes (a test compares them), and `htb-firmware-0.9.bin` is a prop with a few readable texts, not a
firmware that runs.

The reasons behind this game are in [ADR 0010](../../../docs/adr/0010-story-games.md).
