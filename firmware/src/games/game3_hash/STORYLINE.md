# Storyline of game 3: The hash

> **Spoiler, for the workshop leader.** This is the way to the solution. Do not give it to the players.

What the game is and how it is set up: [README.md](README.md).

## The story

The builder of the bomb has read the manual again and switched on the option "hash code". The page that used to show the
code now shows only a fingerprint of it, and he feels safe. The group finds out how that fingerprint is made, and that a
secret with few possibilities stays a weak secret.

## Tools

| Tool | What for |
|---|---|
| a laptop with Wi-Fi and a browser | the web pages of the bomb |
| a second device with internet | the manual on `htb.jmnl.nl` |
| Python 3 with `hashlib`, **or** hashcat | trying all the codes; install it before the game |
| `sha256sum` (Linux) or `shasum -a 256` (macOS) | checking a single guess, and the example of the manual |
| pen and paper | from the code to the wires |

## The way to the solution

| Step | What the players do | What they find |
|---|---|---|
| 1 | steps 1 to 5 of [game 1](../game1_wires/STORYLINE.md): the network, the manual, `/admin`, `/code` | 64 hexadecimal characters instead of a code |
| 2 | recognise the length | 64 characters are 256 bits, so probably SHA-256 |
| 3 | look up "hash code" in the chapter about the admin page of the manual | the recipe: SHA-256 of the code in upper case with the salt directly behind it |
| 4 | find the salt | the number in the name of the network, `HTB-<number>` |
| 5 | repeat the example of the manual | proof that they make the hash in the right way |
| 6 | calculate the hash of every possible code and compare it with the one on `/code` | the code |
| 7 | translate the code and pull the wires, as in [game 1](../game1_wires/STORYLINE.md) | the bomb is defused |

### Trying the codes

- **With a program:** a loop over `0000` to `FFFF`, so 65,536 codes. That takes less than a second.
- **With insight:** the code is an order of five wires, so only 120 codes are possible.
- **With hashcat:** mode 1410, SHA-256 with the salt behind the password. The input is `hash:salt` and the mask is four
  characters from `0123456789ABCDEF`.

## Where groups get stuck

- **They cracked an old hash.** The code, and with it the hash, is replaced when the clock starts: reload `/code`.
- **Lower case.** The code is in upper case, the hash in lower case.
- **An extra character.** No space, hyphen or end of line between or after the code and the salt: `echo` adds one, `printf`
  does not.
- **They search for the hash on the internet.** Because of the salt it is in no table.
- **The tools are not installed.** The network of the bomb has no internet.

## What they learn

- A hash cannot be reversed, but it can be guessed. The number of possible inputs decides how hard that is.
- A salt stops ready-made tables. It does not make a small secret bigger, and it is not a secret itself.
- For passwords there are slow hashes, such as bcrypt and Argon2.
