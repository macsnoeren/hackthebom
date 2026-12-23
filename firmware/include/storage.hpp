#pragma once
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
 * @file       : include/storage.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: What the bomb remembers without power. The ESP8266 has no real EEPROM: the core copies the first 512
 *               bytes of one flash sector to RAM; a write erases the whole sector and writes those bytes back. This is
 *               the only code that uses it, and this header is the one place that documents the layout.
 *
 *               Layout, 512 bytes:
 *               | Byte    | Content                                                                            |
 *               |---------|------------------------------------------------------------------------------------|
 *               | 0       | marker 0x55: the password in 1..20 has been stored; any other value: nothing yet   |
 *               | 1..20   | the 20 digits of the password of games 1 and 3, one value 0..9 per byte            |
 *               | 21..511 | unused                                                                             |
 *
 *               The password of a bomb is on its sticker: a bomb that has one must keep it. So never move or reuse
 *               bytes 0..20. A new value gets bytes of its own from 21 on, with a marker of its own, because these
 *               bytes hold anything on a bomb that never stored it. A change of the layout is an ADR (memory.md).
 *
 *               Updating the firmware keeps the content; "Erase device" on the flasher page wipes it.
 * @date       : 23-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code, taken from main.cpp (plan 0003 step 1, ADR 0006).
 *               23-12-2026 (MS): Comment: game 3 has the password of game 1 (plan 0004 step 2, ADR 0008).
 * @todo       :
 */
#include <Arduino.h>

namespace storage {

constexpr uint8_t WIRES_PASSWORD_DIGITS = 20; ///< Number of digits in the password of games 1 and 3.

/**
 * @brief Reads the password of games 1 and 3.
 * @param password Receives the digits as text, NUL-terminated; left as it is when nothing is stored.
 * @return true when a password was stored; false on a new or erased bomb.
 */
bool loadWiresPassword(char (&password)[WIRES_PASSWORD_DIGITS + 1]);

/**
 * @brief Stores the password of games 1 and 3. Erases and writes the flash sector, so call it only for a new password.
 * @param password The digits as text, every character '0'..'9'.
 * @return true when it was stored; false when a character is not a digit (nothing is written) or the write failed.
 */
bool saveWiresPassword(const char (&password)[WIRES_PASSWORD_DIGITS + 1]);

} // namespace storage

/* END OF FILE */
