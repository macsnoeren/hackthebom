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
 * @file       : src/games/game6_whisper/pin_rules.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of PinRules, see src/games/game6_whisper/pin_rules.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game6_whisper/pin_rules.hpp>

#include <ctype.h>

namespace {

// Only letters that Timer::flashText() can show and that look like no other letter there.
const char *const NAMES[] = {"PAUL", "ELLA", "HUGO", "JULE", "CLEO", "ABEL"};
constexpr uint8_t NAME_COUNT = sizeof(NAMES) / sizeof(NAMES[0]);
constexpr uint8_t DIGIT_RANGE = 10;

} // namespace

PinRules::PinRules() : nameIndex(0), digits{}
{
}

void PinRules::start(RandomFn randomFn)
{
  nameIndex = static_cast<uint8_t>(randomFn(NAME_COUNT));
  for (uint8_t i = 0; i < PIN_LENGTH; i++) {
    digits[i] = static_cast<char>('0' + randomFn(DIGIT_RANGE));
  }
  digits[PIN_LENGTH] = '\0';
}

const char *PinRules::name() const
{
  return NAMES[nameIndex];
}

const char *PinRules::pin() const
{
  return digits;
}

bool PinRules::isName(const char *text) const
{
  const char *expected = name();
  for (uint8_t i = 0; i < NAME_LENGTH; i++) {
    if (toupper(static_cast<unsigned char>(text[i])) != expected[i]) { // also stops at the end of a shorter text
      return false;
    }
  }
  return text[NAME_LENGTH] == '\0';
}

bool PinRules::isPinFormat(const char *text)
{
  for (uint8_t i = 0; i < PIN_LENGTH; i++) {
    if (isdigit(static_cast<unsigned char>(text[i])) == 0) {
      return false;
    }
  }
  return text[PIN_LENGTH] == '\0';
}

uint8_t PinRules::matchingDigits(const char *text) const
{
  uint8_t matching = 0;
  while (matching < PIN_LENGTH && text[matching] == digits[matching]) {
    matching++;
  }
  return matching;
}

uint16_t PinRules::checkMs(uint8_t matching)
{
  return static_cast<uint16_t>(CHECK_BASE_MS + CHECK_DIGIT_MS * matching);
}

/* END OF FILE */
