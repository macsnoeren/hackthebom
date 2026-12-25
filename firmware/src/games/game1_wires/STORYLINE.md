# Storyline of game 1: The wires

> **Spoiler, for the workshop leader.** This is the way to the solution. Do not give it to the players.

What the game is and how it is set up: [README.md](README.md).

## The story

A hacker has planted a bomb and the group has to make it harmless before the time is up. The bomb has a network and web
pages of its own, and its builder used a manual that anybody can read. The group wins by looking around, reading and
calculating, not by pulling a wire and hoping for the best.

## Tools

| Tool | What for |
|---|---|
| a phone or laptop with Wi-Fi and a browser | the web pages of the bomb; one device can connect at a time |
| a second device with internet | the manual on `htb.jmnl.nl`; the network of the bomb has no internet |
| pen and paper, or a calculator with a programmer mode | from hexadecimal to binary |

No hacking tools are needed.

## The way to the solution

| Step | What the players do | What they find |
|---|---|---|
| 1 | connect to `HTB-<number>` with the password on the sticker of the bomb | access to the bomb |
| 2 | open `http://192.168.4.1/` and read the page to the last line | the address of the manual, `htb.jmnl.nl` |
| 3 | read the manual on the device with internet | the bomb has a page `/admin`; a separate page explains how to dismantle it |
| 4 | open `http://192.168.4.1/admin` | no login, and a link "show secret code" at "Deactivation Code" |
| 5 | follow the link to `/code` | the code of this game: four hexadecimal characters |
| 6 | translate the code into the order of the wires, see below | five numbers |
| 7 | find out which wire is number 1, and pull the wires one by one; listen to the beep after each one | the bomb is defused |

### From the code to the wires

Write the four characters in binary and split them **from the right** into groups of three bits. Every group is the number
of a wire and the group on the right is the first wire. The one bit that is left over is always 0.

The example of the manual, `388D`:

```
3    8    8    D
0011 1000 1000 1101

0 011 100 010 001 101
   3   4   2   1   5      read from right to left: 5, 1, 2, 4, 3
```

Check: every number from 1 to 5 occurs exactly once. If not, there is a mistake in the calculation.

## Where groups get stuck

- **They opened `/code` before the start.** The code is replaced when the clock starts: reload the page.
- **They read the groups from left to right.** The first wire is on the right.
- **They count the wires from the wrong side.** The manual says where to look; the bomb should have a `1` at the first wire.
- **They believe the manual.** It says that `/admin` is blocked during the game. It is not.
- **One mistake is allowed.** After it the order stays the same: skip the wire that is already out.

## What they learn

- Documentation that is public helps an attacker as much as an owner.
- A page that is not protected is open, even if nobody links to it.
- Binary and hexadecimal are two ways to write the same number.
