# Storyline of game 2: The code

> **Spoiler, for the workshop leader.** This is the way to the solution. Do not give it to the players.

What the game is and how it is set up: [README.md](README.md).

**This storyline is not complete on purpose.** The players get the C# code on paper from the workshop leader. That code is
not in this repository, so the steps inside it are not described here.

## The story

The group has to defuse a bomb, but the only thing they have is a stack of paper with C# code. Somebody has to be the
computer. Whoever runs the code by hand, line by line and without mistakes, gets into the bomb and can switch it off.

## Tools

| Tool | What for |
|---|---|
| the printed C# code, handed out by the workshop leader | everything the players need to get in and to defuse the bomb |
| pen and paper | keeping track of the value of every variable |
| one device with Wi-Fi and a browser | the web page of the bomb; with a class: on the big screen |

A compiler or a laptop to run the code is not meant to be used: reading the code is the game.

## The way to the solution

| Step | What the players do | What they find |
|---|---|---|
| 1 | divide the printed code over the group | who runs which part |
| 2 | run the code by hand and write down the value of every variable after every line | what they need to get into the bomb and defuse it |
| 3 | let two people do the same part and compare | mistakes, before they cost an attempt |
| 4 | connect to `HTB-<number>` with the Wi-Fi password | access to the bomb |
| 5 | open `http://192.168.4.1/` | one field for the defuse code |
| 6 | enter the code and press "Defuse!" | the bomb is defused |

The five wires do nothing in this game.

## Where groups get stuck

- **Upper and lower case count**, in the Wi-Fi password and in the defuse code.
- **There are three attempts.** The fourth one loses, even with the right code.
- **Reloading the page after entering a code is a new attempt**, because the browser sends the code again.
- **The web page does not say whether a code is right.** The bomb does, with its display and its sound.
- **The bomb ticks twice as fast from the first attempt on.** It stays that way until the end.

## What they learn

- Reading code precisely, and keeping track of what variables hold.
- Checking each other's work before it counts.
- A password that is the same on every device is only secret until one person tells it.
