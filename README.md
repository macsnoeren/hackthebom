[![build](https://github.com/macsnoeren/hackthebom/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/macsnoeren/hackthebom/actions/workflows/build.yml)

# Hack the Bom - Escape room challenge for cyber security

An escape room challenge developed for the Avans University of Applied Sciences minor Cybersecurity: Resilient
against cyber-crime. Students defuse a fake bomb within a time limit. The bomb is an ESP8266 with a timer display,
a buzzer, a button, five wires and its own Wi-Fi access point with a web interface.

**The bomb is a training prop. It contains no explosives.**

- Flash the latest version to your hardware: https://macsnoeren.github.io/hackthebom/
  (updating a bomb? Read [flasher/README.md](flasher/README.md) first, to keep its Wi-Fi password)
- Website for the students, in Dutch, English, French and German: https://htb.jmnl.nl/

## What is where

| Directory | Content |
|---|---|
| [firmware/](firmware/) | PlatformIO project for the bomb (ESP8266, Arduino framework); design in [DESIGN.md](firmware/docs/DESIGN.md) |
| [flasher/](flasher/) | web page that flashes the newest firmware from the browser |
| [htdocs/](htdocs/) | the website for the students (static HTML) |
| [docker/](docker/) | web server image for that website |
| [hardware/](hardware/) | KiCad schematic and printed circuit board, casing (STL), schematic as PDF |
| [documentation/](documentation/) | teacher manual; encrypted, because it contains the solutions |

## Build

The firmware needs [PlatformIO](https://platformio.org/). From the root of the repository:

```
pio run -d firmware                # build
pio test -d firmware -e native     # tests on the computer, no bomb needed
pio run -d firmware -t upload      # flash a connected board
```

The website runs locally on http://localhost:8080 with `docker/start.sh` (needs Docker).

## Release

Every push to GitHub, on any branch, is a release: the [workflow](.github/workflows/build.yml) tests and builds the
firmware, creates a tag and a release, and updates the flasher page.

## License

[GNU General Public License v3.0](LICENSE)
