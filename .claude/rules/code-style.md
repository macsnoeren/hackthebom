---
paths:
  - "firmware/**"
---

# Code style and error handling

Base: the Arduino/ESP8266 core conventions for the API, with a selection of NASA/JPL "Power of 10" and BARR-C
rules for the code we write. Language: C++ as the Arduino framework compiles it (PlatformIO `espressif8266`).

## Formatting
- 2 spaces, no tabs. Max 120 characters per line. LF line endings.
- Opening brace on the same line for `if`/`for`/`while`/`switch`/classes; on its own line for free functions.
- `//` for single-line comments, `///<` for member documentation. No commented-out code: delete it or write
  `TODO(name):`.
- Format with `clang-format` (`firmware/.clang-format`) and do not reformat lines you did not change. The legacy
  files mix 2, 3 and 4 spaces (ADR 0001): a rewritten part gets the new style, an untouched part keeps its own.
- Every file starts with the GPL header block of the project and the `@file`, `@author`, `@description`,
  `@date`, `@version`, `@updates` fields that the existing files carry; add an `@updates` line for your change.

## Naming
- Classes `PascalCase` (`Buzzer`, `Wires`), methods and variables `camelCase`, constants and macros
  `UPPER_CASE`, enum types `PascalCase` or `UPPER_CASE` as the surrounding file does; enumerators `UPPER_CASE`.
- Anything used in only one translation unit is `static` (or in an anonymous namespace). File-scope variables
  get the `s_` prefix in new code.
- No needless abbreviations. One class per header, named after the class (`timer.hpp` holds `Timer`).

## Language and safety
- No recursion and no `goto`. No exceptions, no RTTI, no `std::string`/containers that allocate.
- Every loop has a fixed, demonstrable upper bound. The only endless loop is the Arduino `loop()`.
- Functions are short (guideline <= 60 lines, one responsibility) with minimal variable scope.
- Check every return value or cast to `(void)` deliberately with a reason. Validate parameters of public
  methods and everything that comes from the web client (`server.arg(...)`) or the serial port.
- No pointer arithmetic outside small, obvious helpers. Prefer references and fixed-size arrays.
- Use fixed-width types (`uint8_t`, `uint32_t`), `bool` and `const`/`constexpr` wherever possible. Explicit
  casts for narrowing conversions. `millis()` arithmetic is always `now - start` on unsigned types.
- No magic numbers; use named `constexpr` constants or `enum`. Pin numbers live in one place (`driver.h` or a
  board header), not scattered through the drivers.
- Use the preprocessor sparingly: no macros with side effects, `#if` only for build-flag differences.

## Compiler
- Warnings are bugs: a change may not add a warning to `pio run`. Add `-Wall -Wextra` to `build_flags` only
  through a decision (it also warns on the legacy code).

## Serial output
- `Serial.printf`/`Serial.println` are the log. Keep messages short and in English, use `F("...")` for literals
  to keep them in flash, no output in tight loops or per `loop()` iteration.
- Never print secrets that are not part of the game design; see `game-and-web.md` for the ones that are.
