# Storyline of game 6: The bomb that talks too much

> **Spoiler, for the workshop leader.** This is the way to the solution. Do not give it to the players.

What the game is and how it is set up: [README.md](README.md). The game has not been played with a group yet.

## The story

"There is not a single hole in my software", says the maker, and he is right. But nobody looked at the bomb itself. It gives
away its secrets with light, with time and with sound. The group only has to look, measure and listen.

## Tools

| Tool | What for |
|---|---|
| a phone that films in slow motion, 120 or 240 frames per second | reading the name on the display |
| a laptop with Wi-Fi, and Python 3 (`urllib` or `requests`) | measuring the time of every answer |
| `curl` with `-w '%{time_total}'`, optional | a first measurement by hand |
| a phone or laptop that records sound, and Audacity | measuring the pauses in the ticking |
| a quiet room | the last part |
| a second device with internet | the manual on `htb.jmnl.nl`, only for translating the code into wires |

## The way to the solution

| Step | What the players do | What they find |
|---|---|---|
| 1 | connect to the bomb with the password on the sticker and open `http://192.168.4.1/` | a login with a user of four letters and a PIN of six digits, and two hints |
| 2 | **light:** "I cannot keep a secret for five seconds". Film the display in slow motion for at least five seconds and go through the film frame by frame | a name that flashes by, too fast for the eye |
| 3 | try the name with any PIN | "Wrong PIN" instead of "Unknown user": the name is right |
| 4 | **time:** "when you are on the right track, I need more time". Measure how long the answer takes for the first digits 0 to 9 | one digit takes clearly longer, about 0.12 seconds |
| 5 | keep that digit and do the same for the next one, up to the sixth; let a program do it | the PIN, after about 60 attempts instead of a million |
| 6 | log in | a page that says to be quiet and listen: short is nothing, long is something |
| 7 | **sound:** record the ticking and look at the pauses between the ticks | short and long pauses, and a long silence that comes back |
| 8 | write down the 16 pauses after a silence: short is 0, long is 1 | 16 bits |
| 9 | make four groups of four bits and write them in hexadecimal | the code |
| 10 | pull the wires, as in [game 1](../game1_wires/STORYLINE.md); the 16 bits can be used directly | the bomb is defused |

The program of step 5 sends a login with the known digits, a digit to try and zeros behind it, measures the time, and keeps
the digit that took longest. The last digit shows itself: the login succeeds.

## Where groups get stuck

- **The name is not readable on the film.** Film from close by and with little light. The `B` looks like a small `b`.
- **The measured times jump around.** Wi-Fi is not steady. Measure every digit a few times and keep the **shortest** time, and
  stay close to the bomb.
- **They count the ticks.** The information is in the pauses between them.
- **They start in the middle.** Start directly after the long silence. The first bit is always 0: a good check.
- **They pulled a wrong wire.** The bomb then ticks twice as fast, but the code is still in it.
- **The flashing stops after the login.** That is meant to be: the display has told what it knows.

## What they learn

- Correct software can still leak, through everything around it (side channels).
- A comparison that stops at the first mistake tells how far you were. Secrets are compared in constant time.
- An error message that differs for "wrong name" and "wrong PIN" confirms the name.
