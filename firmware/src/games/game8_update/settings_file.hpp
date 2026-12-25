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
 * @file       : src/games/game8_update/settings_file.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The settings file of game 8 (the forged update), as pure logic without any hardware: its text, its
 * CRC32 and the XOR key stream. Host-tested in test/test_settings_file/.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <stddef.h>
#include <stdint.h>

/**
 * @brief The rules of game 8: a settings file that is encrypted with a key stream used twice and guarded by a CRC32.
 *
 * Every file has exactly LENGTH characters. The standard file is public (htdocs/downloads/default.cfg), so its
 * encrypted copy gives the key stream away. The current file has the serial number that an update must have. No
 * allocation, no Arduino, no output.
 */
class SettingsFile {
public:
  static constexpr uint8_t LENGTH = 105;        ///< Characters of every settings file, without a closing zero.
  static constexpr uint32_t DEFAULT_SERIAL = 0; ///< The serial number in the standard file.

  /** @brief Source of random numbers: returns a value in 0 .. upperExclusive-1. */
  using RandomFn = uint32_t (*)(uint32_t upperExclusive);

  /** @brief What an update was. */
  enum class Update : uint8_t {
    ACCEPTED,     ///< Everything is right and the code may be shown.
    NO_CHANGE,    ///< Everything is right, but the code stays hidden.
    WRONG_LENGTH, ///< Not LENGTH bytes in hex.
    UNREADABLE,   ///< It does not decrypt to a settings file.
    BAD_CHECKSUM, ///< The CRC32 does not match.
    WRONG_SERIAL  ///< A settings file for another bomb.
  };

  /** @brief Creates a game; start() draws the serial number and the key stream. */
  SettingsFile();

  /**
   * @brief Starts a game: a new serial number and a new key stream.
   * @param randomFn Source of random numbers.
   */
  void start(RandomFn randomFn);

  /**
   * @brief One byte of an encrypted file.
   * @param current true for the current settings, false for the standard settings.
   * @param index 0..LENGTH-1.
   * @return The encrypted byte.
   */
  uint8_t encryptedByte(bool current, uint8_t index) const;

  /**
   * @brief Judges an update that a player sends.
   * @param hex The encrypted file in hex, NUL-terminated; white space is skipped.
   * @return What it was.
   */
  Update judge(const char *hex);

  /**
   * @brief The serial number of this game.
   * @return The number.
   */
  uint32_t serialNumber() const;

  /**
   * @brief The CRC32 of zlib, PNG and Ethernet.
   * @param text The bytes.
   * @param length The number of bytes.
   * @return The checksum.
   */
  static uint32_t crc32(const char *text, size_t length);

  /**
   * @brief Writes a readable settings file.
   * @param text Gets LENGTH characters and a closing zero.
   * @param serial The serial number.
   */
  static void write(char (&text)[LENGTH + 1], uint32_t serial);

private:
  /**
   * @brief Reads hex into `buffer`.
   * @param hex The text, NUL-terminated; white space is skipped.
   * @return true for exactly LENGTH bytes.
   */
  bool readHex(const char *hex);

  uint32_t serial;           ///< The serial number of this bomb in this game.
  uint8_t keyStream[LENGTH]; ///< Used for both files: the weakness of this game.
  char standardText[LENGTH + 1];
  char currentText[LENGTH + 1];
  char buffer[LENGTH + 1]; ///< The update that is being judged.
};

/* END OF FILE */
