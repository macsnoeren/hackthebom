# Game 2: The code

| | |
|---|---|
| Display | `9A 2` |
| For | first-year students |
| Group | one group, or a whole class with one bomb |
| Time | about 50 minutes |
| Prior knowledge | beginner in software development, able to read simple C# code |
| You need | the bomb, a device with Wi-Fi and printouts of the C# code |

## What it is

Participants get C# code on paper. They run it by hand, without a computer, and work out together what comes out. That
gives them what they need to get into the bomb and defuse it. The five wires do nothing in this game.

The solution is not described here: it is in the teacher manual.

## Course of the game

1. The teacher chooses game 2 and the time. The bomb switches to its own protected Wi-Fi network, `HTB-<number>`, with
   the password of this game. It is the same on every bomb.
2. A short press starts the countdown.
3. The players get on the network, open the web page of the bomb and enter the defuse code.

With a whole class: show the web page on the big screen, or open it on the device of a student, and fill in the code
together.

| Event | What happens |
|---|---|
| a code is entered, right or wrong | it counts as an attempt; from the first attempt on the bomb ticks at double speed |
| won | the right code within three attempts |
| lost | the fourth attempt, even with the right code, or the time is over |

The code is case-sensitive. An empty field is not an attempt.

## Web pages

Only `/`, with the field for the code.

## On the serial port, for the teacher

The name and password of the Wi-Fi network, and every code that the players enter (`webDefusingCode:`).

## Files

| File | Content |
|---|---|
| `game_code.hpp`, `.cpp` | `GameCode`, the module: web requests, double speed, the fixed Wi-Fi password |
| `code_rules.hpp`, `.cpp` | `CodeRules`, the rules: defuse code, attempts, won or lost; tested in `test/test_code_rules/` |
| `game_code_pages.hpp` | the web page and the texts for the dashboard |

The printed C# code gives the players what they need for this game: check the printouts when the password or the
defuse code changes.
