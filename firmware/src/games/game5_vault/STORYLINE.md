# Storyline of game 5: Erik's memory

> **Spoiler, for the workshop leader.** This is the way to the solution. Do not give it to the players.

What the game is and how it is set up: [README.md](README.md). The game has not been played with a group yet.

## The story

Erik, the maker of the bomb, has disappeared. The code is in his vault, behind a password that he can always remember and a
number that "nobody can know". The group gets to know Erik, and then finds out that his vault is just as predictable as he is.

## Tools

| Tool | What for |
|---|---|
| a laptop with Wi-Fi and a browser that shows the source of a page (Ctrl+U) | the pages of the bomb |
| a second device with internet | the page about the maker on `htb.jmnl.nl` |
| Python 3 with `hashlib`, **or** hashcat with a word list of their own | cracking the password |
| Python 3, or a calculator and patience | predicting the next number |
| pen and paper | the two equations |

## The way to the solution

**Part 1: the password**

| Step | What the players do | What they find |
|---|---|---|
| 1 | connect to the bomb with the password on the sticker and open `http://192.168.4.1/` | a login, and a hint: something Erik loves and a year he will never forget |
| 2 | read the source of the page | a comment about `robots.txt` |
| 3 | open `/robots.txt`, and then the file that search engines have to stay away from | a backup with a salt and a hash, and how the hash is made |
| 4 | read "About the maker" under "Service and maintenance" in the manual | the names and the years in Erik's life, and how he puts a password together |
| 5 | make a list of every name with every year | 24 candidates |
| 6 | calculate SHA-256 of the salt followed by the candidate, for all of them, and compare | the password |
| 7 | log in | the vault |

With hashcat step 6 is mode 1420, SHA-256 with the salt in front of the password. The input is `hash:salt`.

**Part 2: the vault**

| Step | What the players do | What they find |
|---|---|---|
| 8 | read the page of the vault | the last five numbers `x1` to `x5`, and the formula: next = (a × previous + c) mod 65537 |
| 9 | write the formula down for two pairs of numbers and subtract them: `c` disappears | `a = (x3 - x2) / (x2 - x1)`, modulo 65537 |
| 10 | calculate `a`; dividing is multiplying by the inverse here, `pow(n, -1, 65537)` in Python 3.8 or newer | `a` |
| 11 | calculate `c = x2 - a × x1`, modulo 65537 | `c` |
| 12 | predict `x4` and `x5` as a check, and then the next number | the number that opens the vault |
| 13 | translate the code and pull the wires, as in [game 1](../game1_wires/STORYLINE.md) | the bomb is defused |

A group that does not know the inverse can let a program try all 65,537 values of `a`.

## Where groups get stuck

- **They guess the password on the login page.** Every wrong one closes the login for ten seconds. Cracking the hash on the
  laptop has no limit.
- **The order.** The salt comes first here. In game 3 it comes last.
- **The password has a capital and no space.** The manual says so.
- **An ordinary division.** `a` has to be a whole number modulo 65537.
- **They try numbers in the vault.** After three wrong ones it is closed for a minute: check with `x4` and `x5` first.

## What they learn

- What people tell about themselves is a word list for an attacker (OSINT).
- `robots.txt` hides nothing; it points the way.
- A salt does not help when the password can be guessed.
- An ordinary random function is a formula. For secrets a cryptographic random generator is needed.
