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
 * @file       : test/test_smoke/test_main.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Smoke test of the native (host) test environment. It proves that `pio test -e native`
 *               compiles and runs a Unity suite; the pure-logic suites of plan 0001 come next to it.
 * @date       : 22-12-2026
 * @version    : 1.0
 * @updates    : 22-12-2026 (MS): Initial code (plan 0001 step 2, ADR 0002).
 * @todo       :
 */
#include <unity.h>

void setUp(void)
{
}

void tearDown(void)
{
}

static void test_native_environment_runs(void)
{
  TEST_ASSERT_EQUAL_INT(4, 2 + 2);
}

int main(int argc, char **argv)
{
  (void)argc; // Unity does not take command-line arguments.
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_native_environment_runs);
  return UNITY_END();
}
