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
 * @file       : test/test_service_rules/test_main.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Unity tests of ServiceRules, the rules of game 4.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <stdio.h>
#include <string.h>

#include <games/game4_technician/service_rules.hpp>
#include <unity.h>

namespace {

// A repeatable source of random numbers: the Lehmer generator.
uint32_t s_seed = 1;

uint32_t randomBelow(uint32_t upperExclusive)
{
  s_seed = static_cast<uint32_t>((static_cast<uint64_t>(s_seed) * 48271U) % 2147483647U);
  return s_seed % upperExclusive;
}

using Reply = ServiceRules::Reply;
ServiceRules s_rules;

void expect(Reply expected, const char *line)
{
  TEST_ASSERT_EQUAL_INT(static_cast<int>(expected), static_cast<int>(s_rules.consoleLine(line)));
}

} // namespace

void setUp(void)
{
  s_rules.start(randomBelow);
}

void tearDown(void)
{
}

static void test_the_default_login_opens_the_console()
{
  expect(Reply::ASK_PASSWORD, "service");
  expect(Reply::WELCOME, "b00m-2017");
  expect(Reply::REPORTS, "reports");
  expect(Reply::HELP, "help");
  expect(Reply::STATUS, "status");
  expect(Reply::PROMPT, "");
  expect(Reply::UNKNOWN, "reboot");
  expect(Reply::LOGOUT, "exit");
}

static void test_a_wrong_login_or_password_is_refused_and_hangs_up()
{
  expect(Reply::ASK_PASSWORD, "erik");
  expect(Reply::DENIED, "b00m-2017");
  expect(Reply::ASK_PASSWORD, "service");
  expect(Reply::DENIED, "wrong");
  expect(Reply::ASK_PASSWORD, "service");
  expect(Reply::HANG_UP, "");
}

static void test_a_new_connection_has_to_log_in_again()
{
  expect(Reply::ASK_PASSWORD, "service");
  expect(Reply::WELCOME, "b00m-2017");
  s_rules.openConsole();
  expect(Reply::ASK_PASSWORD, "reports");
}

static void test_one_report_inside_the_list_is_hidden_but_can_be_found()
{
  for (uint16_t game = 0; game < 500; game++) {
    s_rules.start(randomBelow);
    uint8_t hidden = 0;
    for (uint8_t i = 0; i < ServiceRules::REPORT_COUNT; i++) {
      hidden = static_cast<uint8_t>(hidden + (s_rules.isHidden(i) ? 1 : 0));
      char number[8];
      (void)snprintf(number, sizeof(number), "%u", s_rules.reportNumber(i));
      TEST_ASSERT_EQUAL_UINT(3, strlen(number));
      TEST_ASSERT_EQUAL_UINT8(i, s_rules.reportIndex(number));
    }
    TEST_ASSERT_EQUAL_UINT8(1, hidden);
    TEST_ASSERT_FALSE(s_rules.isHidden(0));
    TEST_ASSERT_FALSE(s_rules.isHidden(ServiceRules::REPORT_COUNT - 1));
  }
}

static void test_other_numbers_are_no_report()
{
  TEST_ASSERT_EQUAL_UINT8(ServiceRules::NO_REPORT, s_rules.reportIndex(""));
  TEST_ASSERT_EQUAL_UINT8(ServiceRules::NO_REPORT, s_rules.reportIndex("-1"));
  TEST_ASSERT_EQUAL_UINT8(ServiceRules::NO_REPORT, s_rules.reportIndex("99"));
  TEST_ASSERT_EQUAL_UINT8(ServiceRules::NO_REPORT, s_rules.reportIndex("99999"));
}

static void test_only_the_role_admin_is_an_administrator()
{
  TEST_ASSERT_FALSE(ServiceRules::isAdmin(""));
  TEST_ASSERT_FALSE(ServiceRules::isAdmin("session="));
  TEST_ASSERT_FALSE(ServiceRules::isAdmin("session=bG9naW49dGVjaG5pY2lhbjtyb2xlPWd1ZXN0")); // the cookie of a guest
  TEST_ASSERT_TRUE(ServiceRules::isAdmin("session=bG9naW49dGVjaG5pY2lhbjtyb2xlPWFkbWlu"));  // role=admin
  TEST_ASSERT_TRUE(ServiceRules::isAdmin("a=b; session=bG9naW49dGVjaG5pY2lhbjtyb2xlPWFkbWlu; c=d"));
  TEST_ASSERT_TRUE(ServiceRules::isAdmin("session=cm9sZT1hZG1pbg=="));             // "role=admin" alone
  TEST_ASSERT_TRUE(ServiceRules::isAdmin("session=cm9sZT1hZG1pbjtsb2dpbj1lcmlr")); // first field
  TEST_ASSERT_FALSE(ServiceRules::isAdmin("session=cm9sZT1hZG1pbnM="));            // "role=admins"
  TEST_ASSERT_FALSE(ServiceRules::isAdmin("session=role=admin"));                  // not encoded
}

static void test_a_very_long_cookie_does_no_harm()
{
  char cookie[600] = "session=";
  memset(cookie + 8, 'Q', sizeof(cookie) - 9);
  cookie[sizeof(cookie) - 1] = '\0';
  TEST_ASSERT_FALSE(ServiceRules::isAdmin(cookie));
}

int main(int, char **)
{
  UNITY_BEGIN();
  RUN_TEST(test_the_default_login_opens_the_console);
  RUN_TEST(test_a_wrong_login_or_password_is_refused_and_hangs_up);
  RUN_TEST(test_a_new_connection_has_to_log_in_again);
  RUN_TEST(test_one_report_inside_the_list_is_hidden_but_can_be_found);
  RUN_TEST(test_other_numbers_are_no_report);
  RUN_TEST(test_only_the_role_admin_is_an_administrator);
  RUN_TEST(test_a_very_long_cookie_does_no_harm);
  return UNITY_END();
}

/* END OF FILE */
