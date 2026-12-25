# Storyline of game 4: The sloppy technician

> **Spoiler, for the workshop leader.** This is the way to the solution. Do not give it to the players.

What the game is and how it is set up: [README.md](README.md). The game has not been played with a group yet.

## The story

Erik has handed the maintenance of the bomb over to a technician, who left everything on the factory settings because "that
works fine". Nothing he did is a disaster on its own. Together his small shortcuts lead from an open port straight to the
deactivation code.

## Tools

| Tool | What for |
|---|---|
| a laptop with Wi-Fi and a browser with developer tools (F12) | the web pages and the cookie |
| `nmap` | finding the open ports |
| `nc` (netcat), `telnet` or PuTTY in "raw" mode | the service console |
| `base64`, CyberChef (downloaded beforehand) or the console of the browser with `atob()` and `btoa()` | reading and changing the cookie |
| `curl`, optional | sending the changed cookie without a browser |
| a second device with internet | the manual on `htb.jmnl.nl` |

## The way to the solution

| Step | What the players do | What they find |
|---|---|---|
| 1 | connect to the bomb with the password on the sticker and open `http://192.168.4.1/` | a note: factory settings, and a service console that is not for a browser |
| 2 | `nmap 192.168.4.1` | port 80, and port 2323 |
| 3 | `nc 192.168.4.1 2323` | a console that asks for a login |
| 4 | read "Service and maintenance" in the manual | the factory login, the same for every bomb |
| 5 | log in and type `help`, then `reports` | a list of five of the six reports, and the address of a report |
| 6 | look at the numbers: they follow each other, but one is missing | the number of the hidden report |
| 7 | open `http://192.168.4.1/report?id=<missing number>` | the page `/panel`, and that the browser remembers the role in the cookie `session` |
| 8 | open `/panel` | refused: the role is guest. The browser now has the cookie |
| 9 | decode the cookie with base64 | readable text with a login and a role |
| 10 | change the role to the one that may see the code, encode it again, replace the cookie and reload `/panel` | the code |
| 11 | translate the code and pull the wires, as in [game 1](../game1_wires/STORYLINE.md) | the bomb is defused |

The cookie is in the developer tools under Application (Chrome, Edge) or Storage (Firefox).

## Where groups get stuck

- **Port 2323 is closed.** The console opens when the clock starts.
- **The console stops answering.** There is one connection at a time: a new one replaces the old one. After three wrong logins
  it hangs up; just connect again.
- **They read only the reports in the list.** The last report says that one was taken out.
- **They think base64 is encryption.** There is no key, so there is nothing to crack.
- **A line end in the cookie.** `echo` adds one before the encoding; `printf` or `echo -n` does not.

## What they learn

- Scanning a network and talking to a service that is not a website.
- Default passwords are public passwords.
- Leaving something out of a list does not protect it: the bomb has to check who may read it (IDOR).
- Never trust what the client says about its own rights. Encoding is not encryption.
