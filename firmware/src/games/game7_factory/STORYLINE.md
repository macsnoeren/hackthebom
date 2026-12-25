# Storyline of game 7: The factory under pressure

> **Spoiler, for the workshop leader.** This is the way to the solution. Do not give it to the players.

What the game is and how it is set up: [README.md](README.md). The game has not been played with a group yet.

## The story

The bomb is part of the control system of a chemical plant. The controller gives the code in maintenance mode, and anybody
on the network can switch that on. But the vessel is under pressure: whoever switches before thinking trips the safety
system and loses five minutes. First understand the process, then touch it.

## Tools

| Tool | What for |
|---|---|
| a laptop with Wi-Fi and a browser | the page with the values of the plant |
| `nmap` | finding the port |
| a Modbus program (`mbpoll`, QModMaster), **or** Python 3 with `pymodbus` or only `socket` | reading and writing registers |
| a second device with internet | the register table on `htb.jmnl.nl` |
| a calculator with a programmer mode, or Python | from decimal to hexadecimal |

The bomb knows the Modbus functions 1, 3, 4, 5 and 6. Let the program write **one** value at a time (functions 5 and 6); the
functions that write several at once (15 and 16) are refused.

## The way to the solution

| Step | What the players do | What they find |
|---|---|---|
| 1 | connect to the bomb with the password on the sticker and open `http://192.168.4.1/` | pressure and temperature, the word Modbus/TCP, and a warning about maintenance mode |
| 2 | `nmap -p 1-1024 192.168.4.1` | port 502, the standard port of Modbus |
| 3 | read "The industrial model" under "Service and maintenance" in the manual | a register table of revision A, and that everything has moved up in revision B |
| 4 | **only read:** registers 0 to 63 | a few values that are not 0 |
| 5 | compare them with the pressure and temperature on the web page | how far the table has moved; the same distance goes for all other addresses, also for the coil |
| 6 | stop the pump and open the valve completely | the pressure drops |
| 7 | wait and watch until the pressure is **below** 100 kPa, about a minute | it is safe now |
| 8 | switch maintenance mode on, a coil | the register of the code is no longer 0 |
| 9 | read that register and write the number in hexadecimal, four characters | the code |
| 10 | translate the code and pull the wires, as in [game 1](../game1_wires/STORYLINE.md) | the bomb is defused |

## Where groups get stuck

- **Port 502 is not in the scan.** The standard scan of `nmap` skips it: give the range. The port opens when the clock starts.
- **Everything is one off.** Some programs count from 1, such as `mbpoll`; the manual counts from 0.
- **They follow the table of the manual without checking.** It is for another revision.
- **They only open the valve.** The pump keeps the pressure up: do both.
- **They switch too early.** That costs five minutes and the plant starts again. With less than five minutes left the game is
  lost.
- **They close the valve or start the pump again.** When the pressure is back at 100 kPa, maintenance mode ends.
- **"Illegal data address".** There are 64 registers and 16 coils; do not ask for more.

## What they learn

- Modbus has no login: whoever can reach the controller controls it. So the network around it has to be separated.
- In a factory a wrong command has consequences in the real world. Safety comes before speed.
- Documentation can be out of date. Check it by reading before you write.
