# The games

Every game has its own folder with everything that belongs to it: rules, sounds, web pages and a README. The number in
the folder name is the number on the display of the bomb (`9A 1` is game 1).

| Folder | Game | For | In short |
|---|---|---|---|
| [game1_wires/](game1_wires/) | 1, The wires | Cyber Security minor, 4 to 6 people | find the right order and pull out the five wires |
| [game2_code/](game2_code/) | 2, The code | first-year students, a group or a whole class | run C# code on paper and enter the defuse code on the web page |
| [game3_hash/](game3_hash/) | 3, The hash | Cyber Security minor, 4 to 6 people | game 1, but with a hash to crack first |
| [game4_technician/](game4_technician/) | 4, The sloppy technician | beginners, 4 to 6 people | a small network, left on its factory settings |
| [game5_vault/](game5_vault/) | 5, Erik's memory | Cyber Security minor, 4 to 6 people | a password and a vault that are easier to predict than they look |
| [game6_whisper/](game6_whisper/) | 6, The bomb that talks too much | Cyber Security minor, 4 to 6 people | watch, listen and measure |
| [game7_factory/](game7_factory/) | 7, The factory under pressure | Cyber Security minor or automation, 4 to 6 people | take over an industrial controller, safely |
| [game8_update/](game8_update/) | 8, The forged update | Cyber Security minor, advanced, 4 to 6 people | make the bomb accept your settings |

Games 4 to 8 are new (ADR 0010, proposed) and have not been played on a bomb yet. They all end with the wires of game 1 and share `game_story.hpp`,
`.cpp`: the wires, the sounds, the password and the style of the pages.

Each game takes about 50 minutes; for games 4 to 8 that is an estimate. The READMEs do not contain the solutions, codes or passwords; the solutions are in
the teacher manual.

## What all games share

The teacher chooses the game and the time with the button and starts the game with a short press. The countdown, the
display, the end (`YEAH` or `LOSE`), the Wi-Fi access point and the dashboard are the same for every game and are not
in these folders: see `src/main.cpp` and `src/dashboard.cpp`. Every game is lost when the time is over.

## Files in a folder

| File | Content |
|---|---|
| `README.md` | what the game is and how it is played |
| `game_<name>.hpp`, `.cpp` | the module: a subclass of `Game` (`include/game.hpp`) |
| `game_<name>_pages.hpp` | the web pages of the game and its texts for the dashboard |
| other `.hpp`, `.cpp` | the rules as pure logic, tested on the computer (`test/`) |

Adding a game: section 8 of [DESIGN.md](../../docs/DESIGN.md).
