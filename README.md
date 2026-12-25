<p align="center">
  <img src="htdocs/bomb.svg" alt="Drawing of the fake bomb: red sticks, five coloured wires and a display with a countdown" width="640">
</p>

# Hack The Bom

[![build](https://github.com/macsnoeren/hackthebom/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/macsnoeren/hackthebom/actions/workflows/build.yml)

An escape room game for cyber security education. A group gets a fake bomb with a running clock and has to defuse it
before the time is up: by investigating, sharing what they find and deciding together.

Developed for the minor *Cybersecurity: Resilient against cyber-crime* of Avans University of Applied Sciences.

> **The bomb is a training prop. It contains no explosives.** Always tell the players, and do not leave it unattended where
> others could take it for a real one.

## The games

The bomb holds eight games. The teacher chooses one with the button on the bomb.

| | Game | For | What the players do |
|---|---|---|---|
| 1 | [The wires](firmware/src/games/game1_wires/README.md) | Cyber Security minor, 4 to 6 people | hack like an ethical hacker and pull out five wires in the right order |
| 2 | [The code](firmware/src/games/game2_code/README.md) | first-year students, a group or a whole class | run C# code on paper to find out how to defuse the bomb |
| 3 | [The hash](firmware/src/games/game3_hash/README.md) | Cyber Security minor, 4 to 6 people | as game 1, but crack a hash first |
| 4 | [The sloppy technician](firmware/src/games/game4_technician/README.md) | beginners, 4 to 6 people | look around on a small network that was left on its factory settings |
| 5 | [Erik's memory](firmware/src/games/game5_vault/README.md) | Cyber Security minor, 4 to 6 people | get into the vault of a maker who is easy to predict |
| 6 | [The bomb that talks too much](firmware/src/games/game6_whisper/README.md) | Cyber Security minor, 4 to 6 people | watch, listen and measure |
| 7 | [The factory under pressure](firmware/src/games/game7_factory/README.md) | Cyber Security minor or automation, 4 to 6 people | take over an industrial controller, safely |
| 8 | [The forged update](firmware/src/games/game8_update/README.md) | Cyber Security minor, advanced, 4 to 6 people | make the bomb accept your settings |

A game takes about 50 minutes. The solutions are not in these descriptions: they are in the teacher manual, which is stored
encrypted in [documentation/](documentation/).

## How it works

The bomb is an ESP8266 board (D1 mini lite) with a countdown on a 7-segment display, a buzzer, a button and five wires. It
has its own Wi-Fi network with web pages and needs no internet.

1. Power the bomb with a USB cable. It opens the network `HTB-<number>-INFO`, with a dashboard for the teacher at
   `http://192.168.4.1/`: what each game is, and how to start it.
2. Choose the game and the time with the button. The bomb switches to the protected network of the game.
3. Start the clock. The bomb ticks until the players win, make too many mistakes or run out of time.

The players also have a website, in Dutch, English, French and German: <https://htb.jmnl.nl/>

## Make or update a bomb

- **Hardware:** the [schematic](hardware/HackTheBom%20Schematic.pdf), the printed circuit board (KiCad) and the casing (STL)
  are in [hardware/](hardware/).
- **Firmware:** flash the newest version from Chrome or Edge at <https://macsnoeren.github.io/hackthebom/>.
  Updating a bomb? Leave **Erase device** unticked, or its Wi-Fi password is lost. See
  [flasher/README.md](flasher/README.md).

## Repository

| Directory | Content |
|---|---|
| [firmware/](firmware/) | the software of the bomb: a PlatformIO project (ESP8266, Arduino framework) |
| [firmware/src/games/](firmware/src/games/) | the games, one folder each |
| [firmware/docs/](firmware/docs/) | [design](firmware/docs/DESIGN.md), decisions and plans |
| [flasher/](flasher/) | the web page that flashes the newest firmware from the browser |
| [htdocs/](htdocs/) | the website for the players (static HTML) |
| [docker/](docker/) | the web server image for that website |
| [hardware/](hardware/) | schematic, printed circuit board and casing |
| [documentation/](documentation/) | the teacher manual, encrypted |

## Development

The firmware needs [PlatformIO](https://platformio.org/). From the root of the repository:

```
pio run -d firmware                # build
pio test -d firmware -e native     # tests on the computer, no bomb needed
pio run -d firmware -t upload      # flash a connected bomb
pio device monitor -d firmware     # serial monitor
```

- **New game:** a game is a module of its own; see section 8 of [DESIGN.md](firmware/docs/DESIGN.md).
- **Website:** `docker/start.sh` serves it on <http://localhost:8080> (needs Docker).
- **Release:** every push to GitHub, on any branch, is a release. The [workflow](.github/workflows/build.yml) tests and
  builds the firmware, creates a tag and a release, and updates the flasher page.

## License

[GNU General Public License v3.0](LICENSE)
