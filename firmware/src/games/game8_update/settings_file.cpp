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
 * @file       : src/games/game8_update/settings_file.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of SettingsFile, see src/games/game8_update/settings_file.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game8_update/settings_file.hpp>

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace {

// The file without its last line. Fixed width: every file is equally long.
constexpr char BODY_FORMAT[] = "; HackTheBom settings\n"
                               "version=09\n"
                               "serial=%08lx\n"
                               "minutes=50\n"
                               "sound=1\n"
                               "show_code=0\n"
                               "note=ERIK\n";
constexpr char FIRST_LINE[] = "; HackTheBom settings\n";
constexpr char SERIAL_KEY[] = "\nserial=";
constexpr char SHOW_CODE[] = "\nshow_code=1\n";
constexpr char CHECKSUM_KEY[] = "crc32=";
constexpr uint8_t CHECKSUM_LINE = 15; // "crc32=", 8 hex characters and the end of the line

constexpr uint32_t CRC_POLYNOMIAL = 0xEDB88320UL; // reflected
constexpr uint32_t CRC_ALL_ONES = 0xFFFFFFFFUL;
constexpr uint8_t BYTE_BITS = 8;
constexpr uint32_t BYTE_RANGE = 256;
constexpr uint32_t WORD_RANGE = 65536;
constexpr uint8_t WORD_BITS = 16;
constexpr int HEX_BASE = 16;
constexpr uint8_t NIBBLE_BITS = 4;
constexpr uint8_t LETTER_A = 10; // the value of the hex digit 'a'

} // namespace

SettingsFile::SettingsFile() : serial(DEFAULT_SERIAL), keyStream{}, standardText{}, currentText{}, buffer{}
{
}

void SettingsFile::start(RandomFn randomFn)
{
  serial = (randomFn(WORD_RANGE) << WORD_BITS) | (1 + randomFn(WORD_RANGE - 1)); // never DEFAULT_SERIAL
  for (uint8_t i = 0; i < LENGTH; i++) {
    keyStream[i] = static_cast<uint8_t>(randomFn(BYTE_RANGE));
  }
  write(standardText, DEFAULT_SERIAL);
  write(currentText, serial);
}

uint8_t SettingsFile::encryptedByte(bool current, uint8_t index) const
{
  if (index >= LENGTH) {
    return 0;
  }
  const char plain = current ? currentText[index] : standardText[index];
  return static_cast<uint8_t>(static_cast<uint8_t>(plain) ^ keyStream[index]);
}

uint32_t SettingsFile::serialNumber() const
{
  return serial;
}

uint32_t SettingsFile::crc32(const char *text, size_t length)
{
  uint32_t crc = CRC_ALL_ONES;
  for (size_t i = 0; i < length; i++) {
    crc ^= static_cast<uint8_t>(text[i]);
    for (uint8_t bit = 0; bit < BYTE_BITS; bit++) {
      crc = ((crc & 1U) != 0) ? (crc >> 1) ^ CRC_POLYNOMIAL : crc >> 1;
    }
  }
  return crc ^ CRC_ALL_ONES;
}

void SettingsFile::write(char (&text)[LENGTH + 1], uint32_t serial)
{
  const int body = snprintf(text, sizeof(text), BODY_FORMAT, static_cast<unsigned long>(serial));
  if (body != LENGTH - CHECKSUM_LINE) { // LENGTH and the format do not belong together: a test catches this
    text[0] = '\0';
    return;
  }
  (void)snprintf(text + body, sizeof(text) - static_cast<size_t>(body), "%s%08lx\n", CHECKSUM_KEY,
                 static_cast<unsigned long>(crc32(text, static_cast<size_t>(body)))); // always fits
}

bool SettingsFile::readHex(const char *hex)
{
  uint8_t length = 0;
  uint8_t high = 0;
  bool haveHigh = false;
  for (; *hex != '\0'; hex++) { // bounded: the caller limits the length of the text
    const unsigned char character = static_cast<unsigned char>(*hex);
    if (isspace(character) != 0) {
      continue;
    }
    if (isxdigit(character) == 0 || length >= LENGTH) {
      return false;
    }
    const uint8_t digit =
        static_cast<uint8_t>(isdigit(character) != 0 ? character - '0' : tolower(character) - 'a' + LETTER_A);
    if (haveHigh) {
      buffer[length] = static_cast<char>((high << NIBBLE_BITS) | digit);
      length++;
    } else {
      high = digit;
    }
    haveHigh = !haveHigh;
  }
  buffer[length] = '\0';
  return length == LENGTH && !haveHigh;
}

SettingsFile::Update SettingsFile::judge(const char *hex)
{
  if (!readHex(hex)) {
    return Update::WRONG_LENGTH;
  }
  for (uint8_t i = 0; i < LENGTH; i++) {
    buffer[i] = static_cast<char>(static_cast<uint8_t>(buffer[i]) ^ keyStream[i]);
  }
  buffer[LENGTH] = '\0';

  const char *checksumLine = &buffer[LENGTH - CHECKSUM_LINE];
  if (strncmp(buffer, FIRST_LINE, strlen(FIRST_LINE)) != 0 ||
      strncmp(checksumLine, CHECKSUM_KEY, strlen(CHECKSUM_KEY)) != 0) {
    return Update::UNREADABLE;
  }
  const unsigned long checksum = strtoul(checksumLine + strlen(CHECKSUM_KEY), nullptr, HEX_BASE);
  if (checksum != crc32(buffer, LENGTH - CHECKSUM_LINE)) {
    return Update::BAD_CHECKSUM;
  }
  const char *serialLine = strstr(buffer, SERIAL_KEY);
  if (serialLine == nullptr || strtoul(serialLine + strlen(SERIAL_KEY), nullptr, HEX_BASE) != serial) {
    return Update::WRONG_SERIAL;
  }
  return (strstr(buffer, SHOW_CODE) != nullptr) ? Update::ACCEPTED : Update::NO_CHANGE;
}

/* END OF FILE */
