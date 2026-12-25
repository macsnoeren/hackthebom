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
 * @file       : test/test_vault_rules/test_main.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Unity tests of VaultRules, the rules of game 5.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <string.h>

#include <games/game5_vault/vault_rules.hpp>
#include <unity.h>

namespace {

// A repeatable source of random numbers: the Lehmer generator.
uint32_t s_seed = 1;

uint32_t randomBelow(uint32_t upperExclusive)
{
  s_seed = static_cast<uint32_t>((static_cast<uint64_t>(s_seed) * 48271U) % 2147483647U);
  return s_seed % upperExclusive;
}

using Result = VaultRules::Result;
VaultRules s_rules;

void expect(Result expected, Result actual)
{
  TEST_ASSERT_EQUAL_INT(static_cast<int>(expected), static_cast<int>(actual));
}

// The inverse of value modulo the prime MODULUS: value ^ (MODULUS - 2).
uint64_t inverse(uint64_t value)
{
  uint64_t result = 1;
  for (uint32_t power = VaultRules::MODULUS - 2; power > 0; power >>= 1) {
    if ((power & 1U) != 0) {
      result = result * value % VaultRules::MODULUS;
    }
    value = value * value % VaultRules::MODULUS;
  }
  return result;
}

} // namespace

void setUp(void)
{
  s_rules.start(randomBelow);
}

void tearDown(void)
{
}

static void test_the_next_number_follows_from_the_used_ones()
{
  constexpr uint64_t M = VaultRules::MODULUS;
  for (uint16_t game = 0; game < 2000; game++) {
    s_rules.start(randomBelow);
    const uint64_t x0 = s_rules.usedNumber(0);
    const uint64_t x1 = s_rules.usedNumber(1);
    const uint64_t x2 = s_rules.usedNumber(2);
    TEST_ASSERT_TRUE(x0 != x1);
    const uint64_t a = (x2 + M - x1) % M * inverse((x1 + M - x0) % M) % M; // as the players do it
    const uint64_t c = (x1 + M - a * x0 % M) % M;
    TEST_ASSERT_EQUAL_UINT32(s_rules.usedNumber(3), (a * x2 + c) % M);
    TEST_ASSERT_EQUAL_UINT32(s_rules.nextNumber(), (a * s_rules.usedNumber(4) + c) % M);
  }
}

static void test_the_password_is_a_word_and_a_year()
{
  for (uint16_t game = 0; game < 200; game++) {
    s_rules.start(randomBelow);
    const size_t length = strlen(s_rules.password());
    TEST_ASSERT_TRUE(length >= 9 && length <= VaultRules::PASSWORD_MAX);
    const char *year = s_rules.password() + length - 4;
    TEST_ASSERT_TRUE(strcmp(year, "1974") == 0 || strcmp(year, "1998") == 0 || strcmp(year, "2003") == 0 ||
                     strcmp(year, "2017") == 0);
  }
}

static void test_a_wrong_password_closes_the_login_for_a_while()
{
  expect(Result::WRONG, s_rules.login("guess", 1000));
  expect(Result::LOCKED, s_rules.login(s_rules.password(), 1000 + VaultRules::LOGIN_LOCK_MS - 1));
  TEST_ASSERT_FALSE(s_rules.isLoggedIn());
  expect(Result::OPEN, s_rules.login(s_rules.password(), 1000 + VaultRules::LOGIN_LOCK_MS));
  TEST_ASSERT_TRUE(s_rules.isLoggedIn());
}

static void test_three_wrong_numbers_close_the_vault_for_a_minute()
{
  const uint32_t wrong = (s_rules.nextNumber() + 1) % VaultRules::MODULUS;
  const uint32_t start = 0xFFFFFFF0UL; // millis() wraps during the lock
  expect(Result::OPEN, s_rules.login(s_rules.password(), 0));
  expect(Result::WRONG, s_rules.unlock(wrong, start));
  expect(Result::WRONG, s_rules.unlock(wrong, start));
  expect(Result::WRONG, s_rules.unlock(wrong, start));
  expect(Result::LOCKED, s_rules.unlock(s_rules.nextNumber(), start + VaultRules::VAULT_LOCK_MS - 1));
  expect(Result::OPEN, s_rules.unlock(s_rules.nextNumber(), start + VaultRules::VAULT_LOCK_MS));
  TEST_ASSERT_TRUE(s_rules.isOpen());
}

static void test_the_vault_stays_closed_without_a_login()
{
  expect(Result::WRONG, s_rules.unlock(s_rules.nextNumber(), 0));
  TEST_ASSERT_FALSE(s_rules.isOpen());
}

int main(int, char **)
{
  UNITY_BEGIN();
  RUN_TEST(test_the_next_number_follows_from_the_used_ones);
  RUN_TEST(test_the_password_is_a_word_and_a_year);
  RUN_TEST(test_a_wrong_password_closes_the_login_for_a_while);
  RUN_TEST(test_three_wrong_numbers_close_the_vault_for_a_minute);
  RUN_TEST(test_the_vault_stays_closed_without_a_login);
  return UNITY_END();
}

/* END OF FILE */
