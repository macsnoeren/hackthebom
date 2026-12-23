/**
 * This file is part of HackTheBom.
 * HackTheBom is free software: you can redistribute it and/or modify it under the
 * terms of the GNU General Public License as published by the Free Software
 * Foundation, either version 3 of the License, or (at your option) any later
 * version.
 *
 * HackTheBom is distributed in the hope that it will be useful, but WITHOUT ANY
 * WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
 * You should have received a copy of the GNU General Public License along with
 * HackTheBom. If not, see <https://www.gnu.org/licenses/>.
 *
 * @file       : src/storage.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of the storage, see include/storage.hpp for the layout. Every function opens the
 *               EEPROM and closes it again: that returns the copy in RAM to the heap.
 * @date       : 23-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code, taken from main.cpp (plan 0003 step 1, ADR 0006).
 * @todo       :
 */
#include <storage.hpp>

#include <EEPROM.h>

namespace storage {

namespace {

constexpr uint16_t SIZE = 512;
constexpr uint8_t WIRES_MARKER_ADDRESS = 0;
constexpr uint8_t WIRES_MARKER = 0x55;
constexpr uint8_t WIRES_PASSWORD_ADDRESS = 1;
constexpr uint8_t DIGIT_RANGE = 10; // a digit 0..9

} // namespace

bool loadWiresPassword(char (&password)[WIRES_PASSWORD_DIGITS + 1])
{
  EEPROM.begin(SIZE); // DYN-ALLOC-OK: the core allocates its 512 B copy; end() frees it.
  const bool stored = EEPROM.read(WIRES_MARKER_ADDRESS) == WIRES_MARKER;
  if (stored) {
    for (uint8_t i = 0; i < WIRES_PASSWORD_DIGITS; i++) {
      // Anything but 0..9 is folded to a digit.
      password[i] = static_cast<char>('0' + (EEPROM.read(WIRES_PASSWORD_ADDRESS + i) % DIGIT_RANGE));
    }
    password[WIRES_PASSWORD_DIGITS] = '\0';
  }
  (void)EEPROM.end(); // nothing was changed, so this writes nothing
  return stored;
}

bool saveWiresPassword(const char (&password)[WIRES_PASSWORD_DIGITS + 1])
{
  for (uint8_t i = 0; i < WIRES_PASSWORD_DIGITS; i++) {
    if (password[i] < '0' || password[i] > '9') {
      return false;
    }
  }

  EEPROM.begin(SIZE); // DYN-ALLOC-OK: the core allocates its 512 B copy; end() frees it.
  for (uint8_t i = 0; i < WIRES_PASSWORD_DIGITS; i++) {
    EEPROM.write(WIRES_PASSWORD_ADDRESS + i, static_cast<uint8_t>(password[i] - '0'));
  }
  EEPROM.write(WIRES_MARKER_ADDRESS, WIRES_MARKER);
  return EEPROM.end(); // writes the sector
}

} // namespace storage

/* END OF FILE */
