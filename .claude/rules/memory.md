---
paths:
  - "firmware/**"
---

# Memory rules

Goal: a small footprint and no heap fragmentation on an ESP8266 class device with about 80 KiB of data RAM, of
which the Wi-Fi stack and the web server already take a large share. The board is `d1_mini_lite` (1 MiB flash).
Numbers below are defaults; change them only through a decision.

## Static by default
- Buffers, contexts and tables are members of the driver, `static` at file scope (`s_` prefix) or storage
  supplied by the caller. Constants and lookup tables are `const`/`constexpr`.
- Large constant data (web pages, images, melodies) goes to flash with `PROGMEM` and is read with the `_P`
  functions (`memcpy_P`, `strlen_P`, `server.send_P`, `F()`). The web pages in `include/games/*_pages.hpp` are
  the example.
- Use the smallest fitting integer type. Order struct and class fields by size to avoid padding.

## Dynamic allocation: only when there is no other way
Allowed in exactly these cases:
1. An Arduino or ESP8266 core API requires it and offers no alternative (the Wi-Fi and web server objects).
2. Once at `setup()`, never freed ("allocate once, never free").
3. Placement `new` of the chosen game in the static buffer in `main.cpp`: once per power cycle, no heap (ADR 0006).

Always:
- Mark it with `// DYN-ALLOC-OK: <reason>` on the same or the previous line.
- No `new`/`malloc` in `loop()`, in a driver `loop(now)` or in a web handler, except case 3. No `realloc`, `strdup`.
- `String` allocates and fragments the heap: not in new code on the runtime path. Use fixed `char` buffers with
  `snprintf`. Where the core API hands you a `String` (`server.arg`, `server.uri`), copy it once into a bounded
  buffer and drop it.

## Stack
- The Arduino `loop()` runs on a small stack (about 4 KiB). No local arrays or structs larger than 128 bytes;
  use a member or a static buffer instead. No VLAs, `alloca` or recursion.
- Deep call chains in web handlers are the usual cause of stack overflow: keep handlers flat.

## EEPROM
- The emulated EEPROM (`EEPROM.begin(512)`) is one flash sector; every `commit()` erases and writes it. Write
  only on a change, never periodically. The layout is documented in `firmware/include/storage.hpp`; a change of the
  layout keeps the existing marker byte compatible or is an ADR.

## Footprint
- Measure before and after every change that adds code or data: the `RAM:` and `Flash:` lines at the end of
  `pio run -d firmware` (used bytes). Report the difference in both for every change.
- Ask first if a change costs more than +2 KiB flash or +256 B RAM.
- Watch the free heap at runtime for changes in the Wi-Fi or web path (`ESP.getFreeHeap()` once at the end of
  `setup()` is acceptable as a log line); the owner measures on hardware.
