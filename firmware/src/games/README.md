# The games

Every game has its own folder with everything that belongs to it: rules, sounds, web pages and a README. The number in
the folder name is the number on the display of the bomb (`9A 1` is game 1).

| Folder | Game | For | In short |
|---|---|---|---|
| [game1_wires/](game1_wires/) | 1, The wires | Cyber Security minor, 4 to 6 people | find the right order and pull out the five wires |
| [game2_code/](game2_code/) | 2, The code | first-year students, a group or a whole class | run C# code on paper and enter the defuse code on the web page |
| [game3_hash/](game3_hash/) | 3, The hash | Cyber Security minor, 4 to 6 people | game 1, but with a hash to crack first |

Each game takes about 50 minutes. The READMEs do not contain the solutions, codes or passwords; the solutions are in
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
