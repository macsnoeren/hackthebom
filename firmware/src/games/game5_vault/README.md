# Game 5: Erik's memory

| | |
|---|---|
| Display | `9A 5` |
| For | students of the Cyber Security minor |
| Group | 4 to 6 people |
| Time | about 50 minutes (estimate, not played with a group yet) |
| Prior knowledge | they know what a hash is and can write a small program |
| You need | the bomb, a laptop with Wi-Fi for the group with the tools installed beforehand, and a second device with internet for the manual: the network of the bomb has no internet |
| Subject | information that people give away, passwords, random numbers |

## What it is

The maker of the bomb has disappeared and the code is in his vault. Participants find out how he thinks, and that people
and computers are both easier to predict than they look. In the end they have to
pull out the five wires in the right order, as in [game 1, The wires](../game1_wires/README.md).

The solution is not described here: it is in the teacher manual.

## How it works

Only pages. The login counts for the whole bomb: one device can connect, by design. Wrong attempts close the login for ten
seconds and the vault, after three, for a minute.

The wires, the sounds of the wires, won and lost and the Wi-Fi password of the bomb are those of game 1. The pages open when
the clock starts; before that they only say so. Everything secret is new at every start.

## Files

| File | Content |
|---|---|
| `game_vault.hpp`, `.cpp` | `GameVault`, the module: derives from `GameStory` (`../game_story.hpp`) |
| `game_vault_pages.hpp` | the pages and the texts for the dashboard |
| `vault_rules.hpp`, `.cpp` | `VaultRules`: the password, the numbers and the locks; pure, tested in `test/test_vault_rules/` |

The story of Erik is on the page about service of the website (`htdocs/`, four languages): a change of the words or years in
`vault_rules.cpp` is a change there too.

The reasons behind this game are in [ADR 0010](../../../docs/adr/0010-story-games.md).
