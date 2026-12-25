# Storyline of game 8: The forged update

> **Spoiler, for the workshop leader.** This is the way to the solution. Do not give it to the players.

What the game is and how it is set up: [README.md](README.md). The game has not been played with a group yet.

## The story

The bomb takes new settings, but only from its manufacturer: they are encrypted, there is a checksum, and the page for it is
"not mentioned anywhere". Three locks, and none of them asks who you are. The group makes a settings file that the bomb
takes for a real one.

## Tools

| Tool | What for |
|---|---|
| a device with internet | the manual and the two downloads on `htb.jmnl.nl` |
| a laptop with Wi-Fi and a browser | the web pages of the bomb |
| `strings`, or a hex editor | readable text in the firmware |
| Python 3 with `zlib`, **or** CyberChef (downloaded beforehand) | XOR, CRC-32 and hexadecimal |

Let the players download both files before the laptop goes to the network of the bomb, or move them with a USB stick.

## The way to the solution

| Step | What the players do | What they find |
|---|---|---|
| 1 | connect to the bomb with the password on the sticker and open `http://192.168.4.1/` | "Show code: off", and that there is a hidden update page |
| 2 | open "Service and maintenance" in the manual and download the firmware and `default.cfg` | the settings file in readable form, 105 bytes |
| 3 | `strings` on the firmware | the address of the update page, and how the encryption and the checksum work |
| 4 | open the update page | two encrypted files in hex: the standard settings, and the settings of this bomb |
| 5 | XOR the encrypted standard settings with the readable `default.cfg` | the key stream |
| 6 | XOR the encrypted settings of this bomb with the same key stream | the settings of this bomb, readable, with its own serial number |
| 7 | change the setting that hides the code, from 0 to 1 | the settings they want |
| 8 | calculate the CRC-32 again over all lines above the last one, end of line included, and write it in lower case hexadecimal | a file with a right checksum |
| 9 | XOR the file with the key stream, write it in hex, 210 characters, and paste it in the form | the bomb accepts the update and shows the code |
| 10 | translate the code and pull the wires, as in [game 1](../game1_wires/STORYLINE.md) | the bomb is defused |

**The short way, for groups that see it.** XOR changes exactly the bit that you change, and CRC-32 is linear. So the
encrypted file can be changed without reading it first.

## Where groups get stuck

The bomb says what is wrong with an update:

| Answer | Usually this |
|---|---|
| 105 bytes, so 210 hex characters | not everything was copied, or an editor added or removed an end of line |
| not a settings file after decryption | the XOR is wrong, or the file was pasted without encryption |
| the checksum is not right | calculated over too much or too little; the last line itself does not count |
| another serial number | they changed `default.cfg` instead of the settings of this bomb |
| accepted, the code stays hidden | a right file in which the setting has not been changed |

Also:

- **They use the files of before the start, or of an earlier game.** The key stream and the serial number are new at every start.
- **Windows line ends.** `default.cfg` has to stay exactly 105 bytes: do not save it again with an editor.

## What they learn

- A key stream may be used only once. With one known text the other one is readable too.
- Encryption hides, it does not prove who made something. A checksum finds accidents, not attackers: anybody can calculate it.
- What is needed is a signature. A hidden address is no protection.
