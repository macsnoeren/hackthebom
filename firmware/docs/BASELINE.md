# Baseline: the firmware before any change under the new rules

Reference for every later step: a change reports its footprint as the difference from these values until a
plan records a new baseline. Recorded 2026-12-22 from a clean build on the owner's machine (`pio run -d firmware`
after `-t clean`). Version 1.2 (`@version` in `src/main.cpp`), git `f00ac80`.

## Environment
| Item | Value |
|---|---|
| PlatformIO Core | 6.2.0 (`~/.platformio/penv/bin/pio`) |
| Platform `espressif8266` | 4.2.1 |
| `framework-arduinoespressif8266` | 3.30102.0 (ESP8266 Arduino core 3.1.2) |
| `toolchain-xtensa` | 2.100300.220621, `xtensa-lx106-elf-g++` (GCC) 10.3.0 |
| `tool-esptoolpy` / `tool-esptool` | 1.30000.201119 / 1.413.0 |
| Library `robtillaart/HT16K33` | 0.4.3 (required `^0.4.1`) |
| Board `d1_mini_lite` | WeMos D1 mini Lite: 80 MHz, 1 MB flash, 80 KB RAM (PlatformIO board table) |

`platformio.ini` pins nothing: the platform, core and library versions above are what PlatformIO resolved
today. CI installs PlatformIO from its `develop` branch and resolves again on every run, so CI numbers can
differ from these; the local clean build is the reference.

## Build
Result: SUCCESS, 0 compiler warnings (project code and framework), with the framework default flags; plan 0001
step 1 confirmed 0 warnings with `-Wall -Wextra` as well. The only output besides compile lines is a
Python `SyntaxWarning` from the core's `elf2bin.py` (`"\s"` escape), not from our code.

## Footprint
| Measure | Used | Of | Share |
|---|---|---|---|
| RAM (`.data` + `.bss`, as `pio run` reports) | 30120 B | 81920 B | 36.8 % |
| Flash (as `pio run` reports) | 560695 B | 958448 B | 58.5 % |
| `firmware.bin` | 564848 B | | |

About 250 KB of the flash is `include/website.hpp` (web pages with inline base64 images in `PROGMEM`).
Free heap at runtime is not measured yet; the owner measures it on hardware when a plan needs it.

## How to reproduce
```
~/.platformio/penv/bin/pio run -d firmware -t clean
~/.platformio/penv/bin/pio run -d firmware 2>&1 | tee build.log
grep -E '^(RAM|Flash):' build.log
grep -c 'warning:' build.log        # expected 0
```

## New baseline after plan 0001 (2026-12-22, accepted by the owner)
Recorded from a clean build (`-t clean`, then `pio run -d firmware`) at the end of plan 0001 step 11, with
`-Wall -Wextra` (ADR 0002), 0 warnings from project files, 25 host tests passing. Later changes report their
footprint as the difference from these values.

| Measure | Used | Of | Share | Versus 1.2 |
|---|---|---|---|---|
| RAM (`.data` + `.bss`, as `pio run` reports) | 29340 B | 81920 B | 35.8 % | -780 B |
| Flash (as `pio run` reports) | 562255 B | 958448 B | 58.7 % | +1560 B |
| `firmware.bin` | 566400 B | | | +1552 B |

Where the flash went (symbol comparison with the 1.2 build, `xtensa-lx106-elf-nm -S`, sum of symbol sizes;
the total differs from the reported delta by alignment): drivers and pure classes as out-of-line, testable code
+1211 B; `/code` and the 404 streamed from flash +972 B; `main.cpp` state functions +183 B; removed `String`,
`printf` and `delay` -723 B; other +29 B. The win melody moved from RAM to flash (+114 B flash, -114 B RAM).

## Delta of plan 0002, game modules (2026-12-23)
Clean build at the end of plan 0002 step 7, 0 warnings, 38 host tests passing. The reference stays the table above
until the owner records a new baseline. The budget of the plan was +128 B RAM and +1 KiB flash.

| Measure | Used | Versus the baseline of 2026-12-22 |
|---|---|---|
| RAM (`.data` + `.bss`, as `pio run` reports) | 29364 B | +24 B |
| Flash (as `pio run` reports) | 562327 B | +72 B |
| `firmware.bin` | 566480 B | +80 B |

`include/website.hpp`, named above, was split into `include/games/game_wires_pages.hpp` and
`include/games/game_code_pages.hpp`; the page text is unchanged.

## Delta of the SVG picture (2026-12-23)
The PNG of the bomb (two base64 copies of 120 KB) was replaced by an SVG in both game pages: RAM 29364 B (+0), flash
338631 B (-223696 B, 35.3 %), `firmware.bin` 342784 B. Versus the baseline of 2026-12-22: +24 B RAM, -223624 B flash.

## Delta of the game 1 page design and the later Wi-Fi start (2026-12-23)
The pages of game 1 got an animated design (14784 to 11529 characters) and the access point starts when the game is
chosen: RAM 29364 B (+0), flash 335367 B (-3264 B, 35.0 %), `firmware.bin` 339520 B. Clean build, 0 warnings, 38 host
tests passing. Versus the baseline of 2026-12-22: +24 B RAM, -226888 B flash.

## Delta of the game 2 page design (2026-12-23)
The page of game 2 got the design of game 1 with a large code field (10166 to 5111 characters); the text under
Dismantling of game 1 was rewritten before (+16 B): RAM 29364 B (+0), flash 330343 B (-5040 B, 34.5 %), `firmware.bin`
334496 B. Clean build, 0 warnings, 38 host tests passing. Versus the baseline of 2026-12-22: +24 B RAM, -231912 B flash.

## Delta of plan 0003, dashboard and games that own what they use (2026-12-23)
Clean build at the end of plan 0003 step 9, 0 warnings, 48 host tests passing. The budget of the plan was +128 B RAM and
+12 KiB flash, against its own reference (RAM 29360 B, flash 329423 B, before step 1).

| Measure | Used | Versus the reference of plan 0003 | Versus the baseline of 2026-12-22 |
|---|---|---|---|
| RAM (`.data` + `.bss`, as `pio run` reports) | 29392 B | +32 B | +52 B |
| Flash (as `pio run` reports) | 337331 B (35.2 %) | +7908 B | -224924 B |
| `firmware.bin` | 341488 B | | -224912 B |

Most of the flash is the text and style of the dashboard, the information pages and the "not found" page. The 512 B copy
of the EEPROM is no longer kept on the heap. The free heap is not measured yet (plan 0003 step 10).

## Delta of plan 0004, game 3 with the hashed wire code (2026-12-23)
Clean build at the end of plan 0004 step 5, 0 warnings, 48 host tests passing. The budget of the plan was +64 B RAM and
+4.5 KiB flash, against the end of plan 0003.

| Measure | Used | Versus the end of plan 0003 | Versus the baseline of 2026-12-22 |
|---|---|---|---|
| RAM (`.data` + `.bss`, as `pio run` reports) | 29428 B | +36 B | +88 B |
| Flash (as `pio run` reports) | 341507 B (35.6 %) | +4176 B | -220748 B |
| `firmware.bin` | 345664 B | +4176 B | -220736 B |

About 1.7 KiB of the flash is SHA-256 from the core (measured in the trial build of the plan), the rest is the module, its
`/code` page and its texts for the dashboard. The free heap is not measured yet (plan 0004 step 6).
