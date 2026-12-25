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
 * @file       : test/test_settings_file/test_main.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Unity tests of SettingsFile, the rules of game 8.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <stdio.h>
#include <string.h>

#include <games/game8_update/settings_file.hpp>
#include <unity.h>

namespace {

// A repeatable source of random numbers: the Lehmer generator.
uint32_t s_seed = 1;

uint32_t randomBelow(uint32_t upperExclusive)
{
  s_seed = static_cast<uint32_t>((static_cast<uint64_t>(s_seed) * 48271U) % 2147483647U);
  return s_seed % upperExclusive;
}

using Update = SettingsFile::Update;
constexpr uint8_t LENGTH = SettingsFile::LENGTH;
constexpr uint8_t BODY = LENGTH - 15; // without the line with the checksum

// Byte for byte htdocs/downloads/default.cfg, which the players download.
constexpr char STANDARD[] = "; HackTheBom settings\nversion=09\nserial=00000000\nminutes=50\nsound=1\nshow_code=0\n"
                            "note=ERIK\ncrc32=ea31dc2b\n";
SettingsFile s_settings;
char s_text[LENGTH + 1];
char s_hex[2 * LENGTH + 1];

void readCurrent()
{
  for (uint8_t i = 0; i < LENGTH; i++) { // as the players do it: the key stream comes from the standard file
    const int key = s_settings.encryptedByte(false, i) ^ STANDARD[i];
    s_text[i] = static_cast<char>(s_settings.encryptedByte(true, i) ^ key);
  }
  s_text[LENGTH] = '\0';
}

void encryptText()
{
  for (uint8_t i = 0; i < LENGTH; i++) {
    const uint8_t key = static_cast<uint8_t>(s_settings.encryptedByte(false, i) ^ STANDARD[i]);
    (void)snprintf(&s_hex[2 * i], 3, "%02x", static_cast<unsigned>(static_cast<uint8_t>(s_text[i]) ^ key));
  }
}

void repairChecksum()
{
  (void)snprintf(&s_text[BODY], sizeof(s_text) - BODY, "crc32=%08lx\n",
                 static_cast<unsigned long>(SettingsFile::crc32(s_text, BODY)));
}

void expect(Update expected)
{
  TEST_ASSERT_EQUAL_INT(static_cast<int>(expected), static_cast<int>(s_settings.judge(s_hex)));
}

} // namespace

void setUp(void)
{
  s_settings.start(randomBelow);
  readCurrent();
}

void tearDown(void)
{
}

static void test_crc32_is_the_one_of_zlib()
{
  TEST_ASSERT_EQUAL_HEX32(0xCBF43926UL, SettingsFile::crc32("123456789", 9));
}

static void test_the_standard_file_is_the_one_on_the_website()
{
  char text[LENGTH + 1];
  SettingsFile::write(text, SettingsFile::DEFAULT_SERIAL);
  TEST_ASSERT_EQUAL_STRING(STANDARD, text);
  TEST_ASSERT_EQUAL_UINT(LENGTH, strlen(text));
}

static void test_the_current_file_can_be_read_with_the_standard_file()
{
  char expected[LENGTH + 1];
  SettingsFile::write(expected, s_settings.serialNumber());
  TEST_ASSERT_EQUAL_STRING(expected, s_text);
}

static void test_a_forged_update_is_accepted()
{
  strstr(s_text, "show_code=0")[10] = '1';
  repairChecksum();
  encryptText();
  expect(Update::ACCEPTED);
}

static void test_the_current_file_itself_changes_nothing()
{
  encryptText();
  expect(Update::NO_CHANGE);
}

static void test_a_change_without_a_new_checksum_is_refused()
{
  strstr(s_text, "show_code=0")[10] = '1';
  encryptText();
  expect(Update::BAD_CHECKSUM);
}

static void test_the_standard_file_has_the_wrong_serial_number()
{
  (void)strcpy(s_text, STANDARD);
  strstr(s_text, "show_code=0")[10] = '1';
  repairChecksum();
  encryptText();
  expect(Update::WRONG_SERIAL);
}

static void test_anything_else_is_refused()
{
  (void)strcpy(s_hex, "");
  expect(Update::WRONG_LENGTH);
  (void)strcpy(s_hex, "zz");
  expect(Update::WRONG_LENGTH);
  memset(s_hex, '0', sizeof(s_hex) - 1);
  s_hex[sizeof(s_hex) - 1] = '\0';
  expect(Update::UNREADABLE);
  s_hex[sizeof(s_hex) - 2] = '\0'; // half a byte short
  expect(Update::WRONG_LENGTH);
}

static void test_white_space_in_the_hex_is_skipped()
{
  encryptText();
  char spaced[sizeof(s_hex) + 4];
  (void)snprintf(spaced, sizeof(spaced), " %.10s\r\n%s", s_hex, s_hex + 10);
  TEST_ASSERT_EQUAL_INT(static_cast<int>(Update::NO_CHANGE), static_cast<int>(s_settings.judge(spaced)));
}

int main(int, char **)
{
  UNITY_BEGIN();
  RUN_TEST(test_crc32_is_the_one_of_zlib);
  RUN_TEST(test_the_standard_file_is_the_one_on_the_website);
  RUN_TEST(test_the_current_file_can_be_read_with_the_standard_file);
  RUN_TEST(test_a_forged_update_is_accepted);
  RUN_TEST(test_the_current_file_itself_changes_nothing);
  RUN_TEST(test_a_change_without_a_new_checksum_is_refused);
  RUN_TEST(test_the_standard_file_has_the_wrong_serial_number);
  RUN_TEST(test_anything_else_is_refused);
  RUN_TEST(test_white_space_in_the_hex_is_skipped);
  return UNITY_END();
}

/* END OF FILE */
