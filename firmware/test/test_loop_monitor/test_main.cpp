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
 * @file       : test/test_loop_monitor/test_main.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Unity tests of LoopMonitor, the warning about a slow loop().
 * @date       : 23-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code (plan 0003 step 8).
 * @todo       :
 */
#include <unity.h>
#include <loop_monitor.hpp>

namespace {

constexpr uint32_t LIMIT = LoopMonitor::LIMIT_MS;
constexpr uint32_t PERIOD = LoopMonitor::REPORT_PERIOD_MS;

LoopMonitor monitor;

} // namespace

void setUp(void)
{
  monitor = LoopMonitor();
}

void tearDown(void)
{
}

static void test_fast_iterations_never_warn(void)
{
  for (uint32_t t = 0; t < 1000; t++) {
    TEST_ASSERT_FALSE(monitor.record(t, t, t + 1));
  }
  TEST_ASSERT_EQUAL_UINT32(0, monitor.loopMs());
}

static void test_exactly_the_limit_is_not_slow(void)
{
  TEST_ASSERT_FALSE(monitor.record(1000, 1000, 1000 + LIMIT));
}

static void test_above_the_limit_warns_at_once(void)
{
  TEST_ASSERT_TRUE(monitor.record(1000, 1030, 1000 + LIMIT + 1));
  TEST_ASSERT_EQUAL_UINT32(LIMIT + 1, monitor.loopMs());
  TEST_ASSERT_EQUAL_UINT32(LIMIT + 1 - 30, monitor.webMs());
}

static void test_warns_once_for_one_slow_iteration(void)
{
  TEST_ASSERT_TRUE(monitor.record(0, 0, 100));
  for (uint32_t t = 100; t < 100 + 3 * PERIOD; t += 10) {
    TEST_ASSERT_FALSE(monitor.record(t, t, t + 10));
  }
  TEST_ASSERT_EQUAL_UINT32(100, monitor.loopMs()); // still that of the last warning
}

static void test_always_slow_warns_once_per_period(void)
{
  uint8_t warnings = 0;
  for (uint32_t t = 0; t < 3 * PERIOD; t += 100) { // iterations of 100 ms, end at 100, 200, ... 30000
    warnings += monitor.record(t, t, t + 100) ? 1 : 0;
  }
  TEST_ASSERT_EQUAL_UINT8(3, warnings); // at 100, 10100 and 20100
}

static void test_period_ends_exactly_after_ten_seconds(void)
{
  TEST_ASSERT_TRUE(monitor.record(0, 0, 100));
  TEST_ASSERT_FALSE(monitor.record(PERIOD - 1, PERIOD - 1, 100 + PERIOD - 1)); // slow, one ms too early
  TEST_ASSERT_TRUE(monitor.record(100 + PERIOD, 100 + PERIOD, 100 + PERIOD));  // a fast one brings the warning out
  TEST_ASSERT_EQUAL_UINT32(100, monitor.loopMs());
}

static void test_reports_the_longest_of_the_quiet_period(void)
{
  TEST_ASSERT_TRUE(monitor.record(0, 0, 60));
  TEST_ASSERT_FALSE(monitor.record(1000, 1000, 1070));
  TEST_ASSERT_FALSE(monitor.record(2000, 2100, 2300)); // the longest: 300 ms, 200 ms of the web server
  TEST_ASSERT_FALSE(monitor.record(3000, 3000, 3080));
  TEST_ASSERT_TRUE(monitor.record(20000, 20000, 20001));
  TEST_ASSERT_EQUAL_UINT32(300, monitor.loopMs());
  TEST_ASSERT_EQUAL_UINT32(200, monitor.webMs());
  TEST_ASSERT_FALSE(monitor.record(40000, 40000, 40001)); // reported once, then forgotten
}

static void test_time_marks_may_wrap(void)
{
  const uint32_t beforeWrap = UINT32_MAX - 20;
  TEST_ASSERT_TRUE(monitor.record(beforeWrap, beforeWrap + 40, beforeWrap + 100)); // from before to after the wrap
  TEST_ASSERT_EQUAL_UINT32(100, monitor.loopMs());
  TEST_ASSERT_EQUAL_UINT32(60, monitor.webMs());
}

static void test_quiet_period_may_wrap(void)
{
  const uint32_t beforeWrap = UINT32_MAX - 200;
  TEST_ASSERT_TRUE(monitor.record(beforeWrap, beforeWrap, beforeWrap + 100));
  TEST_ASSERT_FALSE(monitor.record(beforeWrap + 100, beforeWrap + 100, beforeWrap + 160)); // still before the wrap
  TEST_ASSERT_FALSE(monitor.record(1000, 1000, 1100)); // about 1.2 s later, after it
  TEST_ASSERT_TRUE(monitor.record(PERIOD, PERIOD, PERIOD + 1));
  TEST_ASSERT_EQUAL_UINT32(100, monitor.loopMs());
}

static void test_slow_at_time_zero_starts_the_period(void)
{
  TEST_ASSERT_TRUE(monitor.record(UINT32_MAX - 99, 0, 0)); // the warning is at millis() == 0
  TEST_ASSERT_FALSE(monitor.record(0, 0, 100));
}

int main(int argc, char **argv)
{
  (void)argc; // Unity does not take command-line arguments.
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_fast_iterations_never_warn);
  RUN_TEST(test_exactly_the_limit_is_not_slow);
  RUN_TEST(test_above_the_limit_warns_at_once);
  RUN_TEST(test_warns_once_for_one_slow_iteration);
  RUN_TEST(test_always_slow_warns_once_per_period);
  RUN_TEST(test_period_ends_exactly_after_ten_seconds);
  RUN_TEST(test_reports_the_longest_of_the_quiet_period);
  RUN_TEST(test_time_marks_may_wrap);
  RUN_TEST(test_quiet_period_may_wrap);
  RUN_TEST(test_slow_at_time_zero_starts_the_period);
  return UNITY_END();
}

/* END OF FILE */
