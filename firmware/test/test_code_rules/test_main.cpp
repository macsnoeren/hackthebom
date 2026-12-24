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
 * @file       : test/test_code_rules/test_main.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Unity tests of CodeRules, the rules of game 2 with the attempt rule of firmware 1.2.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code (plan 0002 step 2).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 * @todo       :
 */
#include <games/game2_code/code_rules.hpp>
#include <unity.h>

namespace {

CodeRules s_rules;

void recordWrong(uint16_t times)
{
  for (uint16_t i = 0; i < times; i++) {
    TEST_ASSERT_TRUE(s_rules.record("0000"));
  }
}

} // namespace

void setUp(void)
{
  s_rules.start();
}

void tearDown(void)
{
}

static void test_fresh_game_is_undecided()
{
  TEST_ASSERT_FALSE(s_rules.isWin());
  TEST_ASSERT_FALSE(s_rules.isLose());
  TEST_ASSERT_EQUAL_UINT8(0, s_rules.attemptCount());
}

static void test_the_fixed_code_and_limit_are_those_of_1_2()
{
  TEST_ASSERT_EQUAL_STRING("BC84", CodeRules::CODE);
  TEST_ASSERT_EQUAL_UINT8(3, CodeRules::MAX_ATTEMPTS);
}

static void test_empty_code_is_not_an_attempt()
{
  for (uint8_t i = 0; i < 10; i++) {
    TEST_ASSERT_FALSE(s_rules.record(""));
    TEST_ASSERT_FALSE(s_rules.record(nullptr));
  }
  TEST_ASSERT_EQUAL_UINT8(0, s_rules.attemptCount());
  TEST_ASSERT_FALSE(s_rules.isWin());
  TEST_ASSERT_FALSE(s_rules.isLose());
}

static void test_empty_code_during_the_game_changes_nothing()
{
  recordWrong(3);
  TEST_ASSERT_FALSE(s_rules.record("")); // a plain load of the page sends no code
  TEST_ASSERT_EQUAL_UINT8(3, s_rules.attemptCount());
  TEST_ASSERT_FALSE(s_rules.isLose());
}

static void test_correct_on_the_first_attempt_wins()
{
  TEST_ASSERT_TRUE(s_rules.record("BC84"));
  TEST_ASSERT_TRUE(s_rules.isWin());
  TEST_ASSERT_FALSE(s_rules.isLose());
}

static void test_correct_on_the_third_attempt_wins()
{
  recordWrong(2);
  TEST_ASSERT_FALSE(s_rules.isWin());
  TEST_ASSERT_TRUE(s_rules.record("BC84"));
  TEST_ASSERT_TRUE(s_rules.isWin());
  TEST_ASSERT_FALSE(s_rules.isLose());
}

static void test_three_wrong_attempts_do_not_lose_yet()
{
  recordWrong(3);
  TEST_ASSERT_EQUAL_UINT8(3, s_rules.attemptCount());
  TEST_ASSERT_FALSE(s_rules.isWin());
  TEST_ASSERT_FALSE(s_rules.isLose());
}

static void test_fourth_wrong_attempt_loses()
{
  recordWrong(4);
  TEST_ASSERT_TRUE(s_rules.isLose());
  TEST_ASSERT_FALSE(s_rules.isWin());
}

static void test_correct_on_the_fourth_attempt_loses()
{
  recordWrong(3);
  TEST_ASSERT_TRUE(s_rules.record("BC84"));
  TEST_ASSERT_TRUE(s_rules.isLose());
  TEST_ASSERT_FALSE(s_rules.isWin());
}

static void test_compare_is_exact_and_case_sensitive()
{
  const char *const wrong[] = {"bc84", "BC8", "BC844", " BC84"};
  for (const char *code : wrong) {
    s_rules.start();
    TEST_ASSERT_TRUE(s_rules.record(code));
    TEST_ASSERT_FALSE(s_rules.isWin());
  }
}

static void test_a_lost_game_stays_lost()
{
  recordWrong(256); // a uint8_t counter that wraps would be back at 0
  TEST_ASSERT_TRUE(s_rules.isLose());
  TEST_ASSERT_TRUE(s_rules.record("BC84"));
  TEST_ASSERT_TRUE(s_rules.isLose());
  TEST_ASSERT_FALSE(s_rules.isWin());
}

static void test_start_resets_a_lost_game()
{
  recordWrong(4);
  s_rules.start();
  TEST_ASSERT_FALSE(s_rules.isLose());
  TEST_ASSERT_EQUAL_UINT8(0, s_rules.attemptCount());
  TEST_ASSERT_TRUE(s_rules.record("BC84"));
  TEST_ASSERT_TRUE(s_rules.isWin());
}

static void test_start_resets_a_won_game()
{
  (void)s_rules.record("BC84"); // the result is asserted through isWin()
  TEST_ASSERT_TRUE(s_rules.isWin());
  s_rules.start();
  TEST_ASSERT_FALSE(s_rules.isWin());
}

int main(int argc, char **argv)
{
  (void)argc; // Unity does not take command-line arguments.
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_fresh_game_is_undecided);
  RUN_TEST(test_the_fixed_code_and_limit_are_those_of_1_2);
  RUN_TEST(test_empty_code_is_not_an_attempt);
  RUN_TEST(test_empty_code_during_the_game_changes_nothing);
  RUN_TEST(test_correct_on_the_first_attempt_wins);
  RUN_TEST(test_correct_on_the_third_attempt_wins);
  RUN_TEST(test_three_wrong_attempts_do_not_lose_yet);
  RUN_TEST(test_fourth_wrong_attempt_loses);
  RUN_TEST(test_correct_on_the_fourth_attempt_loses);
  RUN_TEST(test_compare_is_exact_and_case_sensitive);
  RUN_TEST(test_a_lost_game_stays_lost);
  RUN_TEST(test_start_resets_a_lost_game);
  RUN_TEST(test_start_resets_a_won_game);
  return UNITY_END();
}
