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
 * @file       : test/test_pin_rules/test_main.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Unity tests of PinRules, the rules of game 6.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <string.h>

#include <games/game6_whisper/pin_rules.hpp>
#include <unity.h>

namespace {

// A repeatable source of random numbers: the Lehmer generator.
uint32_t s_seed = 1;

uint32_t randomBelow(uint32_t upperExclusive)
{
  s_seed = static_cast<uint32_t>((static_cast<uint64_t>(s_seed) * 48271U) % 2147483647U);
  return s_seed % upperExclusive;
}

PinRules s_rules;

} // namespace

void setUp(void)
{
  s_rules.start(randomBelow);
}

void tearDown(void)
{
}

static void test_the_pin_has_six_digits()
{
  for (uint16_t game = 0; game < 200; game++) {
    s_rules.start(randomBelow);
    TEST_ASSERT_TRUE(PinRules::isPinFormat(s_rules.pin()));
  }
}

static void test_only_six_digits_are_a_pin()
{
  TEST_ASSERT_TRUE(PinRules::isPinFormat("000000"));
  TEST_ASSERT_FALSE(PinRules::isPinFormat(""));
  TEST_ASSERT_FALSE(PinRules::isPinFormat("12345"));
  TEST_ASSERT_FALSE(PinRules::isPinFormat("1234567"));
  TEST_ASSERT_FALSE(PinRules::isPinFormat("12a456"));
}

static void test_the_name_matches_in_upper_and_lower_case()
{
  char lower[PinRules::NAME_LENGTH + 2];
  (void)strcpy(lower, s_rules.name());
  TEST_ASSERT_TRUE(s_rules.isName(lower));
  lower[0] = static_cast<char>(lower[0] + ('a' - 'A'));
  TEST_ASSERT_TRUE(s_rules.isName(lower));
  (void)strcat(lower, "X");
  TEST_ASSERT_FALSE(s_rules.isName(lower));
  TEST_ASSERT_FALSE(s_rules.isName(""));
  TEST_ASSERT_FALSE(s_rules.isName("XXXX"));
}

static void test_the_time_gives_the_pin_away_digit_by_digit()
{
  char guess[] = "000000";
  uint8_t attempts = 0;
  for (uint8_t place = 0; place < PinRules::PIN_LENGTH; place++) {
    uint16_t longest = 0;
    char best = '0';
    for (char digit = '0'; digit <= '9'; digit++) {
      guess[place] = digit;
      attempts++;
      const uint16_t took = PinRules::checkMs(s_rules.matchingDigits(guess));
      if (took > longest) {
        longest = took;
        best = digit;
      }
    }
    guess[place] = best;
  }
  TEST_ASSERT_EQUAL_STRING(s_rules.pin(), guess);
  TEST_ASSERT_EQUAL_UINT8(60, attempts);
}

static void test_a_right_digit_after_a_wrong_one_does_not_count()
{
  char guess[PinRules::PIN_LENGTH + 1];
  (void)strcpy(guess, s_rules.pin());
  guess[1] = (guess[1] == '9') ? '0' : static_cast<char>(guess[1] + 1);
  TEST_ASSERT_EQUAL_UINT8(1, s_rules.matchingDigits(guess));
}

int main(int, char **)
{
  UNITY_BEGIN();
  RUN_TEST(test_the_pin_has_six_digits);
  RUN_TEST(test_only_six_digits_are_a_pin);
  RUN_TEST(test_the_name_matches_in_upper_and_lower_case);
  RUN_TEST(test_the_time_gives_the_pin_away_digit_by_digit);
  RUN_TEST(test_a_right_digit_after_a_wrong_one_does_not_count);
  return UNITY_END();
}

/* END OF FILE */
